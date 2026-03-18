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


/* Public variables ----------------------------------------------------------*/
volatile dds_controller_t dds_controller = {0};





/* =========================================
 *    SET MICROSTEP IN DRV8825
 * ========================================= */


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



/* =========================================
 *    SET MICROSTEP IN DRV8825
 * ========================================= */


static frx_t get_fr2_from_tfr(double tfr, frr_t frr)
{
	double alpha = (frr.ch1 / frr.ch2);
	double fr2 = (1 / (alpha + 1)) * tfr;
	double fr1 = (alpha / (alpha + 1)) * tfr;
	frx_t frx = {
		.fr1 = fr1,
		.fr2 = fr2,
	};
	return frx;
}



/* =========================================
 *    INTERRUPTION CALLBACK
 * ========================================= */


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef * htim)
{
    if (htim->Instance == TIM1)
    {
    	dds_update();
    }
	if (htim->Instance == TIM6)
	{
		HAL_IncTick();
	}
}




