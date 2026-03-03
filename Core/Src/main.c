/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  *
  * Modified by: Thiago Oliveira
  * Date: December, 2025
  *
  ******************************************************************************
  */



/* Includes ------------------------------------------------------------------*/
#include <auxiliary_functions.h>
#include <main.h>


/* Private includes ----------------------------------------------------------*/

#include <stdio.h>
#include <stdbool.h>

// System
#include <error_handler.h>
#include <system_clock_config.h>
#include <mpu_config.h>
#include <period_elapsed_cb.h>


// Peripherals
#include <spi1_init.h>
#include <spi3_init.h>
#include <dma_init.h>
#include <gpio_init.h>
#include <tim1_init.h>
#include <tim8_init.h>

// Auxiliary functions
#include "lvgl.h"
#include "drivers/display/ili9341/lv_ili9341.h"
#include "ili9341_driver_callbacks.h"
#include <touchpad_read_lvgl_callback.h>

// Touch
#include "xpt2046.h"
#include "calibrate_touch.h"
#include "demo.h"

// Screens
#include "init_styles.h"

// System
#include <type_defines.h>


// SCREENS
#include <create_screens.h>
#include <injection/main_screen_injection_mode.h>


// MOTOR CONTROL
#include <motor_control.h>



/* Private typedef -----------------------------------------------------------*/
typedef StaticSemaphore_t osStaticMutexDef_t;



/* Private variables ---------------------------------------------------------*/

/* =========================================
 *    LVGL
 * ========================================= */

lv_display_t *lcd_disp;
volatile int lcd_bus_busy = 0;


/* =========================================
 *    RTOS
 * ========================================= */

// MUTEXES
osMutexId_t channels_info_mutex_handle;
osStaticMutexDef_t channels_info_mutex_control_block;
const osMutexAttr_t channels_info_mutex_attributes = {
  .name = "channels_info_mutex",
  .cb_mem = &channels_info_mutex_control_block,
  .cb_size = sizeof(channels_info_mutex_control_block),
};

// TASKS

osThreadId_t lvgl_task_handle;                 // LVGL TASK
const osThreadAttr_t lvgl_task_attributes = {
	.name       = "lvgl_task",
	.stack_size = 1024 * 4 * 2,
	.priority   = (osPriority_t)osPriorityNormal
};


osThreadId_t motor_control_task_handle;        // MOTOR CONTROL TASK
const osThreadAttr_t motor_control_task_attributes = {
	.name       = "motor_control_task",
	.stack_size = 1024 * 4,
	.priority   = (osPriority_t)osPriorityAboveNormal
};


/* =========================================
 *    TOUCH
 * ========================================= */

XPT2046_Handler touch_handler;
XPT2046_ConnectionData cnt_touch = {
    .hspi     = &hspi1,
    .cs_port  = TOUCH_CS_GPIO_Port,
    .cs_pin   = TOUCH_CS_Pin,
    .irq_port = TOUCH_IRQ_GPIO_Port,
    .irq_pin  = TOUCH_IRQ_Pin,
    .exti_irq = TOUCH_IRQ_EXTI_IRQn
};


/* =========================================
 *    LOGIC
 * ========================================= */

motor_params_t last_ch1_params_ = {
	.state        = CHANNEL_STATE__STOPPED,
	.target_type  = TARGET__VOLUME,
	.target_value = 0.0,
	.target_unit  = UNIT__ML,
	.flow_rate    = 0.0,
	.flow_unit    = UNIT__ML_PER_MIN
};

motor_params_t last_ch2_params_ = {
	.state        = CHANNEL_STATE__STOPPED,
	.target_type  = TARGET__VOLUME,
	.target_value = 0.0,
	.target_unit  = UNIT__ML,
	.flow_rate    = 0.0,
	.flow_unit    = UNIT__ML_PER_MIN
};

motor_params_t last_uf_params_ = {
	.state        = CHANNEL_STATE__STOPPED,
	.target_type  = TARGET__VOLUME,
	.target_value = 0.0,
	.target_unit  = UNIT__ML,
	.flow_rate    = 0.0,
	.flow_unit    = UNIT__ML_PER_MIN
};

double last_syringe_diameter_ch1_ = 14.5;
double last_syringe_diameter_ch2_ = 14.5;

double K_ch1_ = 0.0990779783;
double K_ch2_ = 0.0990779783;

int current_microstep_ch1_;
int current_microstep_ch2_;


/* EXPORTED ---------------------------------*/

// CURRENT OPERATION MODE
extern pump_mode_t current_operation_mode;

// MOTOR PARAMS STRUCT
extern motor_params_t ch1_params;
extern motor_params_t ch2_params;
extern motor_params_t uf_params;

// MICROFLUIDICS PARAM
extern frr_t current_frr;

// SYRINGE DIAMETERS
extern double current_syringe_diameter_ch1;
extern double current_syringe_diameter_ch2;

extern motor_target_control_t ch1_target;
extern motor_target_control_t ch2_target;


/* Debug private variables --------------------------------------------------*/

// Touch
#if DEBUG_TOUCH
lv_obj_t *ui_touch_marker;
#endif // DEBUG_TOUCH



/* Private function prototypes -----------------------------------------------*/

// LVGL
void ui_init(lv_display_t *disp);

// TASKS
void lvgl_task_callback(void * argument);
void motor_control_task_callback(void * argument);

// TOUCH
void touchpad_read_cb(lv_indev_t * indev, lv_indev_data_t * data);





/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

	/* =========================================
	 *    Initial configurations
	 * ========================================= */

	// MPU Configuration
	mpu_config_wrapper();

	// Reset of all peripherals, Initializes the Flash interface and the Systick.
	HAL_Init();

  	// Configure the system clock
	system_clock_config_wrapper();

	// RTOS kernel initialize
	osKernelInitialize();


	/* =========================================
	 *    Peripherals
	 * ========================================= */

	// General GPIO
	gpio_init_wrapper();

	// DMA
	dma_init_wrapper();

	// SPI
	spi1_init_wrapper();
	spi3_init_wrapper();

	// TIMERS
	tim1_init_wrapper();
	tim8_init_wrapper();



	// Para garantir que PWM esteja parado antes de mexer
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_3);
//
//	HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_SET);
//	__HAL_TIM_SET_PRESCALER(&htim1, 2399); // 240MHz / 2400 = 100kHz
//	__HAL_TIM_SET_AUTORELOAD(&htim1, 199); // 100kHz / 500Hz - 1 = 199
//	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 100); // 50% duty cycle
//	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);


	/* =========================================
	 *    TOUCH
	 * ========================================= */


	/* =========================================
	 *    RTOS features
	 * ========================================= */

	// MUTEXES
	channels_info_mutex_handle = osMutexNew(&channels_info_mutex_attributes);

	// TASKS
	lvgl_task_handle = osThreadNew(
			lvgl_task_callback,
			NULL,
			&lvgl_task_attributes
	);

	motor_control_task_handle = osThreadNew(
			motor_control_task_callback,
			NULL,
			&motor_control_task_attributes
	);

	/* =========================================
	 *    Scheduler start
	 * ========================================= */

	 osKernelStart();
}



/* =========================================
 *    Tasks Callbacks
 * ========================================= */


/* LVGL -------------------------------------*/

void lvgl_task_callback(void * argument)
{
	// Initialize LVGL
	// XPT2046_InitTouch(&touch1, 20, &cnt_touch);
	lv_init();

	// Initiliaze LCD I/O
	if (lcd_io_init() != HAL_OK) return;

	// Create the LVGL display object with ILI9341 driver
	lcd_disp = lv_ili9341_create(LCD_H_RES, LCD_V_RES, LV_LCD_FLAG_NONE, lcd_send_cmd, lcd_send_color);
	lv_display_set_rotation(lcd_disp, LV_DISPLAY_ROTATION_90);


	// Allocate draw buffers on the heap. In this example we use two partial buffers of 1/10th size of the screen
	lv_color_t * buf1 = NULL;
	lv_color_t * buf2 = NULL;

	uint32_t buf_size = LCD_H_RES * LCD_V_RES / 10 * lv_color_format_get_size(lv_display_get_color_format(lcd_disp));

	buf1 = lv_malloc(buf_size);
	if(buf1 == NULL)
	{
		LV_LOG_ERROR("display draw buffer malloc failed");
		return;
	}

	buf2 = lv_malloc(buf_size);
	if(buf2 == NULL)
	{
		LV_LOG_ERROR("display buffer malloc failed");
		lv_free(buf1);
		return;
	}
	lv_display_set_buffers(lcd_disp, buf1, buf2, buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);


	XPT2046_InitTouch(&touch_handler, 20, &cnt_touch);  // 20ms

#if CALIBRATE_TOUCH
	XPT2046_CalibrateTouch(&touch1);
#endif //CALIBRATE_TOUCH

	// DISPLAY 1
	touch_handler.coef.Dx1 = 0xFFFFD1A61B400000LL;
	touch_handler.coef.Dx2 = 0x000000206F520000LL;
	touch_handler.coef.Dx3 = 0x0299EC6347B80000LL;
	touch_handler.coef.Dy1 = 0xFFFFFFFCE2800000LL;
	touch_handler.coef.Dy2 = 0X00001F42D73A0000LL;
	touch_handler.coef.Dy3 = 0xFFF63560CF180000LL;
	touch_handler.coef.D   = 0x0001D9744B000000LL;

	touch_handler.fl_interrupt = 1;

	lv_indev_t * indev = lv_indev_create();
	lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
	lv_indev_set_read_cb(indev, (lv_indev_read_cb_t)touchpad_read_cb);

	// Init styles
	init_styles();

	// Create screens
	create_screens();

	// Load main screen
	main_screen_load__injection_mode__(SETTING_OPTION__NO_OPTION);


#if DEBUG_TOUCH
	ui_touch_marker = lv_canvas_create(lv_screen_active());
	lv_obj_set_size(ui_touch_marker, 10, 10);
	lv_obj_set_style_bg_color(ui_touch_marker, lv_palette_main(LV_PALETTE_RED), 0);
	lv_obj_set_style_bg_opa(ui_touch_marker, LV_OPA_COVER, 0);
	lv_obj_set_style_radius(ui_touch_marker, LV_RADIUS_CIRCLE, 0);
	lv_obj_remove_flag(ui_touch_marker, LV_OBJ_FLAG_CLICKABLE); // Do not interter touch
#endif


	for(;;)
	{
		lv_timer_handler();
		osDelay(10);
	}
}


/* MOTOR CONTROL ----------------------------*/

void motor_control_task_callback(void * argument)
{
	for(;;)
	{
		// Wait until lvgl task notify to wake up
		uint32_t flags = osThreadFlagsWait(0x01|0x02|0x03, osFlagsWaitAny, osWaitForever);

		motor_params_t ch1_params_;
		motor_params_t ch2_params_;
		motor_params_t uf_params_;

		if (flags & 0x01)
		{

			// Declare motors params
			pump_mode_t current_operation_mode_;


			double syringe_diameter_ch1_;
			double syringe_diameter_ch2_;


			frr_t flow_rate_ratio_;

			// Get motors params
			{
				osMutexAcquire(channels_info_mutex_handle, osWaitForever);

				// OPERATION MODE
				current_operation_mode_ = current_operation_mode;

				// MOTOR PARAMS
				ch1_params_ = ch1_params;
				ch2_params_ = ch2_params;
				uf_params_  = uf_params;

				// SYRINGE DIAMETER
				syringe_diameter_ch1_ = current_syringe_diameter_ch1;
				syringe_diameter_ch2_ = current_syringe_diameter_ch2;

				// FLOW RATE RATIO
				flow_rate_ratio_ = current_frr;


				// motors_params_ = motors_params;
				osMutexRelease(channels_info_mutex_handle);
			}

			// Get k
			if (syringe_diameter_ch1_ != last_syringe_diameter_ch1_)
			{
				K_ch1_ = get_K_fullmode(syringe_diameter_ch1_);
				last_syringe_diameter_ch1_ = syringe_diameter_ch1_;
			}


			if (syringe_diameter_ch2_ != last_syringe_diameter_ch2_)
			{
				K_ch2_ = get_K_fullmode(syringe_diameter_ch2_);
				last_syringe_diameter_ch2_ = syringe_diameter_ch2_;
			}

			if (current_operation_mode_ == PUMP_MODE__INJECTION)
			{
				bool update_ch1 = !(motor_params_equal(&ch1_params_, &last_ch1_params_));
				bool update_ch2 = !(motor_params_equal(&ch2_params_, &last_ch2_params_));

				if (update_ch1)
				{
					switch (ch1_params_.state)
					{
					// STOPPED
					case CHANNEL_STATE__STOPPED:
						HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
						break;

					// GO BACKWARD
					case CHANNEL_STATE__GO_BACKWARD:
						set_microstep_drv8825(CHANNEL__CH1, MICROSTEP__1);
						constant_move(CHANNEL__CH1, CHANNEL_STATE__GO_BACKWARD);
						break;

					// GO FORWARD
					case CHANNEL_STATE__GO_FORWARD:
						set_microstep_drv8825(CHANNEL__CH1, MICROSTEP__1);
						constant_move(CHANNEL__CH1, CHANNEL_STATE__GO_FORWARD);
						break;

					// INFUSING
					case CHANNEL_STATE__INFUSING:
						HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_RESET);
						double flow_rate_ch1_ = get_flow_rate_ml_per_min(ch1_params_.flow_rate, ch1_params_.flow_unit);
						current_microstep_ch1_ = set_microstep(CHANNEL__CH1, flow_rate_ch1_, K_ch1_);
						int pps = (int)(flow_rate_ch1_/K_ch1_);

						motor_apply_pps(&htim1, TIM_CHANNEL_2, pps, current_microstep_ch1_);
						break;
					}


					// Update last params
					last_ch1_params_ = ch1_params_;
				}

				if (update_ch2)
				{
					switch (ch2_params_.state)
					{
					// STOPPED
					case CHANNEL_STATE__STOPPED:
						HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_3);
						break;

					// GO BACKWARD
					case CHANNEL_STATE__GO_BACKWARD:
						set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);
						constant_move(CHANNEL__CH2, CHANNEL_STATE__GO_BACKWARD);
						break;

					// GO FORWARD
					case CHANNEL_STATE__GO_FORWARD:
						set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);
						constant_move(CHANNEL__CH2, CHANNEL_STATE__GO_FORWARD);
						break;

					// INFUSING
					case CHANNEL_STATE__INFUSING:
						HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_RESET);
						double flow_rate_ch2_ = get_flow_rate_ml_per_min(ch2_params_.flow_rate, ch2_params_.flow_unit);
						current_microstep_ch2_ = set_microstep(CHANNEL__CH2, flow_rate_ch2_, K_ch2_);
						int pps = (int)(flow_rate_ch2_/K_ch2_);
						motor_apply_pps(&htim8, TIM_CHANNEL_3, pps, current_microstep_ch2_);
						break;
					}

					// Update last params
					last_ch2_params_ = ch2_params_;
				}
			}

//			if (update_uf)
//			{
//				// calcular e aplicar
//			}

		}
	}
}


/* =========================================
 *    Touch callback
 * ========================================= */

void touchpad_read_cb(lv_indev_t * indev, lv_indev_data_t * data)
{
	touchpad_read_lvgl_callback(indev, data, &touch_handler);
}


