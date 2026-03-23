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

// Auxiliary functions
#include <lvgl.h>
#include <drivers/display/ili9341/lv_ili9341.h>
#include <ili9341_driver_callbacks.h>
#include <touchpad_read_lvgl_callback.h>

// Touch
#include <xpt2046.h>
#include <calibrate_touch.h>
#include <demo.h>

// Screens
#include <init_styles.h>

// System
#include <type_defines.h>


// SCREENS
#include <create_screens.h>
#include <injection/main_screen_injection_mode.h>
#include <microfluidics/main_screen_microfluidics_mode.h>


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

osMutexId_t lvgl_mutex_handle;
osStaticMutexDef_t lvgl_mutex_control_block;
const osMutexAttr_t lvgl_mutex_attributes = {
  .name = "lvgl_mutex",
  .cb_mem = &lvgl_mutex_control_block,
  .cb_size = sizeof(lvgl_mutex_control_block),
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
 *    EXPORTED
 * ========================================= */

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

// DDS CONTROLLER
extern volatile dds_controller_t dds_controller;

// CHANNEL STATE (USED IN USER INTERFACE)
extern channel_state_t channel_state_ch1;
extern channel_state_t channel_state_ch2;
extern channel_state_t channel_state_uf;

// FLAG: RUN AGAIN
extern int run_ch1;
extern int run_ch2;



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


	/* =========================================
	 *    TOUCH
	 * ========================================= */


	/* =========================================
	 *    RTOS features
	 * ========================================= */

	// MUTEXES
	channels_info_mutex_handle = osMutexNew(&channels_info_mutex_attributes);
	lvgl_mutex_handle = osMutexNew(&lvgl_mutex_attributes);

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
	 *    Initial settings
	 * ========================================= */

	{
	    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	    DWT->CYCCNT = 0;
	    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
	}


	dds_controller.active_channels = CHANNEL__NO_CHANNEL;


//	HAL_GPIO_WritePin(CH2_STEP_GPIO_Port, CH2_STEP_Pin, GPIO_PIN_SET);

	/* =========================================
	 *    Scheduler start
	 * ========================================= */

	 osKernelStart();
}





/* =========================================
 *    LVGL TASK CALLBACK
 * ========================================= */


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
		osMutexAcquire(lvgl_mutex_handle, osWaitForever);
		lv_timer_handler();
		osMutexRelease(lvgl_mutex_handle);
		osDelay(10);
	}
}





/* =========================================
 *    MOTOR CONTROL TASK CALLBACK
 * ========================================= */


void motor_control_task_callback(void * argument)
{
	const double timer_frequency = 20000.0;


	pump_mode_t current_operation_mode_;

	motor_params_t ch1_params_;
	motor_params_t ch2_params_;
	motor_params_t uf_params_;

	frr_t flow_rate_ratio_ = {
		.ch1 = 1,
		.ch2 = 1
	};

	double syringe_diameter_ch1_ = 14.5;
	double syringe_diameter_ch2_ = 14.5;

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

	int run_ch1_;
	int run_ch2_;


	for(;;)
	{
		// Wait until lvgl task notify to wake up
		uint32_t flag = osThreadFlagsWait(0x01|0x02|0x04|0x08, osFlagsWaitAny, osWaitForever);


		if (flag & 0x01)
		{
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

				// RUN CHANNELS
				run_ch1_ = run_ch1;
				run_ch1  = 0;
				run_ch2_ = run_ch2;
				run_ch2  = 0;


				// motors_params_ = motors_params;
				osMutexRelease(channels_info_mutex_handle);
			}


			/* =========================================
			 *    INJECTION MODE
			 * ========================================= */

			// MODE: INJECTION
			if (current_operation_mode_ == PUMP_MODE__INJECTION)
			{
				/* =========================================
				 *    CHANNEL 1
				 * ========================================= */

				bool update_ch1 = (!(motor_params_equal(&ch1_params_, &last_ch1_params_))) ||
						           !(ch1_params_.flow_rate == 0 && ch1_params_.target_value == 0);

				if (update_ch1 && (run_ch1_ == 1))
				{
					switch (ch1_params_.state)
					{
						// PAUSED
						case CHANNEL_STATE__PAUSED:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_SET);     // DISABLE
							dds_controller.ch1.dds.increment = 0;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0;
							break;
						}

						// STOPPED
						case CHANNEL_STATE__STOPPED:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_SET);     // DISABLE
							dds_controller.ch1.dds.increment = 0;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0;
							break;
						}

						// GO BACKWARD
						case CHANNEL_STATE__GO_BACKWARD:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_SET);   // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH1, MICROSTEP__1);                 // SET MICROSTEP
							dds_controller.ch1.dds.increment = 107374182;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0xFFFFFFFF;
							break;
						}


						// GO FORWARD
						case CHANNEL_STATE__GO_FORWARD:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_RESET); // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH1, MICROSTEP__1);                 // SET MICROSTEP
							dds_controller.ch1.dds.increment = 107374182;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0xFFFFFFFF;
							break;
						}

						// INFUSING
						case CHANNEL_STATE__INFUSING:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_RESET);   // ENABLE
							/* =========================================
							 *    EVALUATE PARAMS
							 * ========================================= */

							// Convert flow rate to mL/sec
							double flow_rate_ml_per_s =
								convert_to_ml_per_sec(ch1_params_.flow_rate, ch1_params_.flow_unit);

							// Get discrete volumetric gain at full mode
							double discrete_volumetric_gain_full_mode =
								get_volumetric_gain_full_mode(syringe_diameter_ch1_);

							// Get microstep
							microstep_t microstep =
								select_microstep(flow_rate_ml_per_s, discrete_volumetric_gain_full_mode);

							// Get discrete volumetric gain af microstep mode
							double discrete_volumetric_gain_microstep_mode =
								discrete_volumetric_gain_full_mode / microstep;

							// Convert target to volume in ml
							double target_volume_ml = convert_target_to_ml(
								ch1_params_.target_type, ch1_params_.target_value, ch1_params_.target_unit, flow_rate_ml_per_s);

							// Get steps target
							uint32_t steps_target = (uint32_t)round(target_volume_ml / discrete_volumetric_gain_microstep_mode);

							// Get pps
							double pps = flow_rate_ml_per_s / discrete_volumetric_gain_microstep_mode;

							// Get increment
							uint32_t increment = (uint32_t)((pps * 4294967296.0) / timer_frequency);


							dds_controller.ch1.dds.increment = increment;
							dds_controller.ch1.steps_target = steps_target;
							dds_controller.ch1.steps_done = 0;

							// Apply microstep to hardware
							set_microstep_drv8825(CHANNEL__CH1, microstep);

							// Set direction
							HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_RESET);

							break;
						}
					} /* switch (ch1_params_.state) */

					// UPDATE ACTIVE CHANNELS
					switch (dds_controller.active_channels)
					{
						case CHANNEL__NO_CHANNEL:
						{
							dds_controller.active_channels = CHANNEL__CH1;
							break;
						}
						case CHANNEL__CH2:
						{
							dds_controller.active_channels = CHANNEL__CH1_AND_CH2;
							break;
						}
						case CHANNEL__MICROFLUIDICS:
						{
							dds_controller.active_channels = CHANNEL__CH1;
							break;
						}
						default:
							break;
					} /* switch (dds_controller.active_channels) */


					// Update last params
					last_ch1_params_ = ch1_params_;
					run_ch1 = 0;
				}


				/* =========================================
				 *    CHANNEL 2
				 * ========================================= */

				bool update_ch2 = (!(motor_params_equal(&ch2_params_, &last_ch2_params_))) ||
								   !(ch2_params_.flow_rate == 0.0 && ch2_params_.target_value == 0.0);

				if (update_ch2 && (run_ch2_ == 1))
				{
					switch (ch2_params_.state)
					{

						// PAUSED
						case CHANNEL_STATE__PAUSED:
						{
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_SET);     // DISABLE
							dds_controller.ch2.dds.increment = 0;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0;
							break;
						}

						// STOPPED
						case CHANNEL_STATE__STOPPED:
						{
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_SET);     // DISABLE
							dds_controller.ch2.dds.increment = 0;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0;
							break;
						}

						// GO BACKWARD
						case CHANNEL_STATE__GO_BACKWARD:
						{
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port,  CH2_EN_Pin,  GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_SET);     // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);                   // SET MICROSTEP
							dds_controller.ch2.dds.increment = 107374182;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0xFFFFFFFF;
							break;
						}


						// GO FORWARD
						case CHANNEL_STATE__GO_FORWARD:
						{
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port,  CH2_EN_Pin,  GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_RESET);   // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);                   // SET MICROSTEP
							dds_controller.ch2.dds.increment = 107374182;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0xFFFFFFFF;
							break;
						}

						// INFUSING
						case CHANNEL_STATE__INFUSING:
						{
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_RESET);     // ENABLE

							/* =========================================
							 *    EVALUATE PARAMS
							 * ========================================= */

							// Convert flow rate to mL/sec
							double flow_rate_ml_per_s =
								convert_to_ml_per_sec(ch2_params_.flow_rate, ch2_params_.flow_unit);

							// Get discrete volumetric gain at full mode
							double discrete_volumetric_gain_full_mode =
								get_volumetric_gain_full_mode(syringe_diameter_ch2_);

							// Get microstep
							microstep_t microstep =
								select_microstep(flow_rate_ml_per_s, discrete_volumetric_gain_full_mode);

							// Get discrete volumetric gain af microstep mode
							double discrete_volumetric_gain_microstep_mode =
								discrete_volumetric_gain_full_mode / microstep;

							// Convert target to volume in ml
							double target_volume_ml = convert_target_to_ml(
								ch2_params_.target_type, ch2_params_.target_value, ch2_params_.target_unit, flow_rate_ml_per_s);

							// Get steps target
							uint32_t steps_target = (uint32_t)round(target_volume_ml / discrete_volumetric_gain_microstep_mode);

							// Get pps
							double pps = flow_rate_ml_per_s / discrete_volumetric_gain_microstep_mode;

							// Get increment
							uint32_t increment = (uint32_t)((pps * 4294967296.0) / timer_frequency);


							dds_controller.ch2.dds.increment = increment;
							dds_controller.ch2.steps_target  = steps_target;
							dds_controller.ch2.steps_done    = 0;

							// Apply microstep to hardware
							set_microstep_drv8825(CHANNEL__CH2, microstep);

							// Set direction
							HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_RESET);

							break;
						}
					} /* switch (ch2_params_.state)*/


					// UPDATE ACTIVE CHANNELS
					switch (dds_controller.active_channels)
					{
						case CHANNEL__NO_CHANNEL:
						{
							dds_controller.active_channels = CHANNEL__CH2;
							break;
						}
						case CHANNEL__CH1:
						{
							dds_controller.active_channels = CHANNEL__CH1_AND_CH2;
							break;
						}
						case CHANNEL__MICROFLUIDICS:
						{
							dds_controller.active_channels = CHANNEL__CH2;
							break;
						}
						default:
							break;
					} /* switch (dds_controller.active_channels)*/

					// Update last params
					last_ch2_params_ = ch2_params_;
					run_ch2 = 0;
				}
			}



			/* =========================================
			 *    INJECTION MODE
			 * ========================================= */

			if (current_operation_mode_ == PUMP_MODE__MICROFLUIDICS)
			{
				bool update_uf = (!(motor_params_equal(&uf_params_, &last_uf_params_))) ||
					!(uf_params_.flow_rate == 0.0 && uf_params_.target_value == 0.0);

				if (update_uf)
				{
					switch (uf_params_.state)
					{
						// PAUSED
						case CHANNEL_STATE__PAUSED:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_SET);     // DISABLE
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_SET);     // DISABLE
							dds_controller.ch1.dds.increment = 0;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0;
							dds_controller.ch2.dds.increment = 0;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0;
							break;
						}

						// STOPPED
						case CHANNEL_STATE__STOPPED:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_SET);     // DISABLE
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_SET);
							dds_controller.ch1.dds.increment = 0;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0;
							dds_controller.ch2.dds.increment = 0;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0;
							break;
						}

						// GO BACKWARD
						case CHANNEL_STATE__GO_BACKWARD:
						{
							// CHANNEL 1
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port,  CH1_EN_Pin,  GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_SET);     // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH1, MICROSTEP__1);                   // SET MICROSTEP
							dds_controller.ch1.dds.increment = 107374182;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0xFFFFFFFF;

							// CHANNEL 2
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port,  CH2_EN_Pin,  GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_SET);     // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);                   // SET MICROSTEP
							dds_controller.ch2.dds.increment = 107374182;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0xFFFFFFFF;

							break;
						}


						// GO FORWARD
						case CHANNEL_STATE__GO_FORWARD:
						{
							// CHANNEL 1
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_RESET);     // ENABLE
							HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_RESET);   // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH1, MICROSTEP__1);                   // SET MICROSTEP
							dds_controller.ch1.dds.increment = 107374182;
							dds_controller.ch1.dds.accumulator = 0;
							dds_controller.ch1.steps_target = 0xFFFFFFFF;

							// CHANNEL 2
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port,  CH2_EN_Pin,  GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_RESET);   // SET DIRECTION
							set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);                   // SET MICROSTEP
							dds_controller.ch2.dds.increment = 107374182;
							dds_controller.ch2.dds.accumulator = 0;
							dds_controller.ch2.steps_target = 0xFFFFFFFF;

							break;
						}

						// INFUSING
						case CHANNEL_STATE__INFUSING:
						{
							HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_RESET);   // ENABLE
							HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_RESET);   // ENABLE

							/* =========================================
							 *    EVALUATE PARAMS
							 * ========================================= */

							// Convert flow rate to mL/sec
							double flow_rate_ml_per_s =
								convert_to_ml_per_sec(uf_params_.flow_rate, uf_params_.flow_unit);

							// Convert target to volume in ml
							double target_volume_ml = convert_target_to_ml(
								uf_params_.target_type, uf_params_.target_value, uf_params_.target_unit, flow_rate_ml_per_s);

							double alpha = ((double)flow_rate_ratio_.ch1 / (double)flow_rate_ratio_.ch2);

							// Get discrete volumetric gain at full mode
							double discrete_volumetric_gain_full_mode =
								get_volumetric_gain_full_mode(syringe_diameter_ch1_);


							microstep_t microstep;
							double discrete_volumetric_gain_microstep_mode;
							uint32_t steps_target;
							double pps;
							uint32_t increment;

							/* =========================================
							 *    CHANNEL 1
							 * ========================================= */

							// Get flow rate to channel 1 in ml/sec
							double flow_rate_ch1_ml_per_s = flow_rate_ml_per_s * (alpha / (alpha + 1));

							// Get target volume to channel 1 in ml
							double target_volume_ch1_ml = target_volume_ml * (alpha / (alpha + 1));

							// Get microstep
							microstep =
								select_microstep(flow_rate_ch1_ml_per_s, discrete_volumetric_gain_full_mode);

							// Get discrete volumetric gain af microstep mode
							discrete_volumetric_gain_microstep_mode =
								discrete_volumetric_gain_full_mode / microstep;

							// Get steps target
							steps_target = (uint32_t)round(target_volume_ch1_ml / discrete_volumetric_gain_microstep_mode);

							// Get pps
							pps = flow_rate_ch1_ml_per_s / discrete_volumetric_gain_microstep_mode;

							// Get increment
							increment = (uint32_t)((pps * 4294967296.0) / timer_frequency);


							dds_controller.ch1.dds.increment = increment;
							dds_controller.ch1.steps_target = steps_target;
							dds_controller.ch1.steps_done = 0;

							// Apply microstep to hardware
							set_microstep_drv8825(CHANNEL__CH1, microstep);

							// Set direction
							HAL_GPIO_WritePin(CH1_DIR_GPIO_Port, CH1_DIR_Pin, GPIO_PIN_RESET);


							/* =========================================
							 *    CHANNEL 2
							 * ========================================= */

							// Get flow rate to channel 2 in ml/sec
							double flow_rate_ch2_ml_per_s = flow_rate_ml_per_s * (1 / (alpha + 1));

							// Get target volume to channel 2 in ml
							double target_volume_ch2_ml = target_volume_ml * (1 / (alpha + 1));

							// Get microstep
							microstep =
								select_microstep(flow_rate_ch2_ml_per_s, discrete_volumetric_gain_full_mode);

							// Get discrete volumetric gain af microstep mode
							discrete_volumetric_gain_microstep_mode =
								discrete_volumetric_gain_full_mode / microstep;

							// Get steps target
							steps_target = (uint32_t)round(target_volume_ch2_ml / discrete_volumetric_gain_microstep_mode);

							// Get pps
							pps = flow_rate_ch2_ml_per_s / discrete_volumetric_gain_microstep_mode;

							// Get increment
							increment = (uint32_t)((pps * 4294967296.0) / timer_frequency);


							dds_controller.ch2.dds.increment = increment;
							dds_controller.ch2.steps_target = steps_target;
							dds_controller.ch2.steps_done = 0;

							// Apply microstep to hardware
							set_microstep_drv8825(CHANNEL__CH2, microstep);

							// Set direction
							HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_RESET);

							break;
						}
					} /* switch (uf_params_.state) */
				}

				// UPDATE ACTIVE CHANNELS
				dds_controller.active_channels = CHANNEL__CH1_AND_CH2;

				// Update last params
				last_uf_params_ = uf_params_;

			} // endif PUMP_MODE__MICROFLUIDICS
		}

		// STOP CHANNEL 1
		if (flag & 0x02)
		{
			// Get motors params
			{
				osMutexAcquire(channels_info_mutex_handle, osWaitForever);

				// OPERATION MODE
				current_operation_mode_ = current_operation_mode;
				run_ch1 = 0;

				osMutexRelease(channels_info_mutex_handle);
			}

			HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_SET);   // DISABLE
			dds_controller.ch1.dds.increment = 0;
			dds_controller.ch1.dds.accumulator = 0;
			dds_controller.ch1.steps_target = 0;

			if (current_operation_mode_ == PUMP_MODE__INJECTION)
			{
				ch1_run_btn_set_stop__injection();
			}
			else if (current_operation_mode_ == PUMP_MODE__MICROFLUIDICS)
			{
				run_btn_set_stop__microfluidics();
			}
		}


		// STOP CHANNEL 2
		if (flag & 0x04)
		{
			// Get motors params
			{
				osMutexAcquire(channels_info_mutex_handle, osWaitForever);

				// OPERATION MODE
				current_operation_mode_ = current_operation_mode;
				run_ch2 = 0;

				osMutexRelease(channels_info_mutex_handle);
			}

			HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_SET);   // DISABLE
			dds_controller.ch2.dds.increment = 0;
			dds_controller.ch2.dds.accumulator = 0;
			dds_controller.ch2.steps_target = 0;

			if (current_operation_mode_ == PUMP_MODE__INJECTION)
			{
				ch2_run_btn_set_stop__injection();
			}
			else if (current_operation_mode_ == PUMP_MODE__MICROFLUIDICS)
			{
				run_btn_set_stop__microfluidics();
			}
		}


		// STOP BOTH CHANNEL 1 AND CHANNEL 2
		if (flag & 0x08)
		{
			// Get motors params
			{
				osMutexAcquire(channels_info_mutex_handle, osWaitForever);

				// OPERATION MODE
				current_operation_mode_ = current_operation_mode;
				run_ch1 = 0;
				run_ch2 = 0;

				osMutexRelease(channels_info_mutex_handle);
			}


			HAL_GPIO_WritePin(CH1_EN_GPIO_Port, CH1_EN_Pin, GPIO_PIN_SET);   // DISABLE
			HAL_GPIO_WritePin(CH2_EN_GPIO_Port, CH2_EN_Pin, GPIO_PIN_SET);   // DISABLE

			dds_controller.ch1.dds.increment = 0;
			dds_controller.ch1.dds.accumulator = 0;
			dds_controller.ch1.steps_target = 0;

			dds_controller.ch2.dds.increment = 0;
			dds_controller.ch2.dds.accumulator = 0;
			dds_controller.ch2.steps_target = 0;

			if (current_operation_mode_ == PUMP_MODE__INJECTION)
			{
				ch1_run_btn_set_stop__injection();
				ch2_run_btn_set_stop__injection();
			}
			else if (current_operation_mode_ == PUMP_MODE__MICROFLUIDICS)
			{
				run_btn_set_stop__microfluidics();
			}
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


