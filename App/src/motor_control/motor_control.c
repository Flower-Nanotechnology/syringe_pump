/*
 ******************************************************************************
 * @file           : motor_control.c
 * @brief          : Motor control function
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */


/* Includes ------------------------------------------------------------------*/
#include <motor_control.h>


/* Private includes ----------------------------------------------------------*/
#include <main.h>


/* Private variables ---------------------------------------------------------*/
volatile motor_target_control_t ch1_target = {0};
volatile motor_target_control_t ch2_target = {0};


/* Public variables ----------------------------------------------------------*/
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim8;

extern osThreadId_t motor_control_task_handle;




void constant_move(channel_t channel, channel_state_t state)
{
	GPIO_TypeDef * port;
	uint16_t pin;
	TIM_HandleTypeDef * tim;
	unsigned int tim_channel;


	/* GET VARIABLES ----------------------------*/

	switch (channel)
	{
	// CHANNEL 1
	case CHANNEL__CH1:
		port = CH1_DIR_GPIO_Port;
		pin  = CH1_DIR_Pin;
		tim = &htim1;
		tim_channel = TIM_CHANNEL_2;
		break;

	// CHANNEL 2
	case CHANNEL__CH2:
		port = CH2_DIR_GPIO_Port;
		pin  = CH2_DIR_Pin;
		tim = &htim8;
		tim_channel = TIM_CHANNEL_3;
		break;

	// MICROFLUIDICS
	case CHANNEL__MICROFLUIDICS:
		break;

	default:
		break;
	}


	/* SET DIRECTION ----------------------------*/

	switch (state)
	{
	// BACKWARD
	case CHANNEL_STATE__GO_BACKWARD:
		HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
		break;

	// FORWARD
	case CHANNEL_STATE__GO_FORWARD:
		HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
		break;

	default:
		break;
	}


	/* SET FREQUENCY ----------------------------*/
	__HAL_TIM_SET_PRESCALER(tim, 2399);            // 240MHz / 2400 = 100kHz
	__HAL_TIM_SET_AUTORELOAD(tim, 199);            // 100kHz / 199Hz + 1 = 500
	__HAL_TIM_SET_COMPARE(tim, tim_channel, 100);  // 50% duty cycle

	HAL_TIM_PWM_Start(tim, tim_channel);
}



void set_microstep_drv8825(channel_t channel, microstep_t step)
{
	port_v port = {0};
	pin_v  pin  = {0};

	switch (channel)
	{
	// CHANNEL 1
	case CHANNEL__CH1:
		port.M0 = CH1_M0_GPIO_Port;
		port.M1 = CH1_M1_GPIO_Port;
		port.M2 = CH1_M2_GPIO_Port;

		pin.M0 = CH1_M0_Pin;
		pin.M1 = CH1_M1_Pin;
		pin.M2 = CH1_M2_Pin;
		break;

	// CHANNEL 2
	case CHANNEL__CH2:
		port.M0 = CH2_M0_GPIO_Port;
		port.M1 = CH2_M1_GPIO_Port;
		port.M2 = CH2_M2_GPIO_Port;

		pin.M0 = CH2_M0_Pin;
		pin.M1 = CH2_M1_Pin;
		pin.M2 = CH2_M2_Pin;
		break;

	default:
		return;
	}

	switch (step)
	{
	// FULL MODE
	case MICROSTEP__1:
        HAL_GPIO_WritePin(port.M0, pin.M0, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(port.M1, pin.M1, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(port.M2, pin.M2, GPIO_PIN_RESET);
        break;

	// 1/2
	case MICROSTEP__2:
		HAL_GPIO_WritePin(port.M0, pin.M0, GPIO_PIN_SET);
		HAL_GPIO_WritePin(port.M1, pin.M1, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(port.M2, pin.M2, GPIO_PIN_RESET);
        break;

	// 1/4
	case MICROSTEP__4:
		HAL_GPIO_WritePin(port.M0, pin.M0, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(port.M1, pin.M1, GPIO_PIN_SET);
		HAL_GPIO_WritePin(port.M2, pin.M2, GPIO_PIN_RESET);
        break;

	// 1/8
	case MICROSTEP__8:
		HAL_GPIO_WritePin(port.M0, pin.M0, GPIO_PIN_SET);
		HAL_GPIO_WritePin(port.M1, pin.M1, GPIO_PIN_SET);
		HAL_GPIO_WritePin(port.M2, pin.M2, GPIO_PIN_RESET);
        break;

	// 1/16
	case MICROSTEP__16:
		HAL_GPIO_WritePin(port.M0, pin.M0, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(port.M1, pin.M1, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(port.M2, pin.M2, GPIO_PIN_SET);
        break;

	// 1/32
	case MICROSTEP__32:
		HAL_GPIO_WritePin(port.M0, pin.M0, GPIO_PIN_SET);
		HAL_GPIO_WritePin(port.M1, pin.M1, GPIO_PIN_SET);
		HAL_GPIO_WritePin(port.M2, pin.M2, GPIO_PIN_SET);
        break;

	default:
		return;
	}
}



int set_microstep(channel_t channel, double flow_rate_ml_per_min, double k_full_mode)
{
	int mstep = 1;

	if (flow_rate_ml_per_min < ((k_full_mode * MAX_MOTOR_STEP_PER_SECOND)/32))
	{
		set_microstep_drv8825(channel, MICROSTEP__32);
		mstep = 32;
	}
	else if (flow_rate_ml_per_min < ((k_full_mode * MAX_MOTOR_STEP_PER_SECOND)/16))
	{
		set_microstep_drv8825(channel, MICROSTEP__16);
		mstep = 16;
	}
	else if (flow_rate_ml_per_min < ((k_full_mode * MAX_MOTOR_STEP_PER_SECOND)/8))
	{
		set_microstep_drv8825(channel, MICROSTEP__8);
		mstep = 8;
	}
	else if (flow_rate_ml_per_min < ((k_full_mode * MAX_MOTOR_STEP_PER_SECOND)/4))
	{
		set_microstep_drv8825(channel, MICROSTEP__4);
		mstep = 4;
	}
	else if (flow_rate_ml_per_min < ((k_full_mode * MAX_MOTOR_STEP_PER_SECOND)/2))
	{
		set_microstep_drv8825(channel, MICROSTEP__2);
		mstep = 2;
	}
	else if (flow_rate_ml_per_min < (k_full_mode * MAX_MOTOR_STEP_PER_SECOND))
	{
		set_microstep_drv8825(channel, MICROSTEP__1);
		mstep = 1;
	}

	return mstep;
}




void motor_apply_pps(TIM_HandleTypeDef * htim, uint16_t channel, int pps, microstep_t mstep)
{
    if (pps <= 0) {
        HAL_TIM_PWM_Stop(htim, channel);
        return;
    }

    uint32_t target_freq = (uint32_t)pps * (uint32_t)mstep;

    uint32_t timer_clock = 240000000; // 240 MHz
    uint32_t psc = 0;
    uint32_t arr = 0;

    if (target_freq < 4)
    {
        psc = 59999; // 240MHz / 60.000 = 4kHz
    } else if (target_freq < 40) {
        psc = 5999;  // 40kHz
    } else {
        psc = 239;   // 1MHz
    }

    // ARR = (f_timer / (PSC + 1) / freq_alvo) - 1
    uint32_t f_base = timer_clock / (psc + 1);
    arr = (f_base / target_freq) - 1;

    // Overflow protection
    if (arr > 65535) arr = 65535;
    if (arr < 1) arr = 1;

    // Apply to hardware
    __HAL_TIM_SET_PRESCALER(htim, psc);
    __HAL_TIM_SET_AUTORELOAD(htim, arr);
    __HAL_TIM_SET_COMPARE(htim, channel, (arr + 1) / 2); // 50% Duty Cycle

    HAL_TIM_PWM_Start(htim, channel);
}
