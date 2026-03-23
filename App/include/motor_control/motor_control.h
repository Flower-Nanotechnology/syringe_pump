/*
 ******************************************************************************
 * @file           : control_params_defines.h
 * @brief          : Control parameters defines
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_MOTOR_CONTROL_MOTOR_CONTROL_H_
#define INCLUDE_MOTOR_CONTROL_MOTOR_CONTROL_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <main.h>
#include <stm32h7xx_hal.h>
#include <type_defines.h>

/* Public structs ------------------------------------------------------------*/

typedef struct {
	GPIO_TypeDef * M0;
	GPIO_TypeDef * M1;
	GPIO_TypeDef * M2;
} port_v;


typedef struct {
	uint16_t M0;
	uint16_t M1;
	uint16_t M2;
} pin_v;


typedef struct
{
    uint32_t accumulator;
    uint32_t increment;
} dds_motor_t;


typedef struct
{
    dds_motor_t dds;
    uint32_t steps_target;
    uint32_t steps_done;
    bool running;
} pump_channel_t;


typedef struct {
	channel_t active_channels;
	pump_channel_t ch1;
	pump_channel_t ch2;
} dds_controller_t;


typedef struct {
	double fr1;
	double fr2;
} frx_t;



/* Public functions ----------------------------------------------------------*/

void constant_move(channel_t channel, channel_state_t state);
void set_microstep_drv8825(channel_t channel, microstep_t step);
int set_microstep(channel_t channel, double pps_full);
void motor_apply_pps(TIM_HandleTypeDef * htim, uint16_t channel, double pps_micro);



/* Public variables ----------------------------------------------------------*/

extern osThreadId_t motor_control_task_handle;
extern volatile dds_controller_t dds_controller;



/* Private inline functions --------------------------------------------------*/

// Delay bloqueante de alta precisão (em ciclos de clock)
static inline void delay_us_dwt(uint32_t us)
{
    uint32_t startTick = DWT->CYCCNT;
    uint32_t delayTicks = us * (SystemCoreClock / 1000000);
    while ((DWT->CYCCNT - startTick) < delayTicks);
}

static inline void step_motor(channel_t channels_to_run)
{
	switch (channels_to_run)
	{
		case CHANNEL__NO_CHANNEL:
		{
			return;
			break;
		}

		case CHANNEL__CH1:
		{
			CH1_STEP_GPIO_Port->BSRR = (uint32_t)CH1_STEP_Pin; // SET
			delay_us_dwt(2);
			CH1_STEP_GPIO_Port->BSRR = (uint32_t)CH1_STEP_Pin << 16; // RESET
			break;
		}

		case CHANNEL__CH2:
		{
			CH2_STEP_GPIO_Port->BSRR = (uint32_t)CH2_STEP_Pin; // SET
			delay_us_dwt(2);
			CH2_STEP_GPIO_Port->BSRR = (uint32_t)CH2_STEP_Pin << 16; // RESET
			break;
		}

		case CHANNEL__CH1_AND_CH2:
		{
			CH1_STEP_GPIO_Port->BSRR = (uint32_t)CH1_STEP_Pin;  // SET
			CH2_STEP_GPIO_Port->BSRR = (uint32_t)CH2_STEP_Pin;  // SET
			delay_us_dwt(2);
			CH1_STEP_GPIO_Port->BSRR = (uint32_t)CH1_STEP_Pin << 16; // RESET
			CH2_STEP_GPIO_Port->BSRR = (uint32_t)CH2_STEP_Pin << 16; // RESET
			break;
		}

		default:
			break;
	}
}



static inline void dds_update()
{
	bool stop_ch1 = false;
	bool stop_ch2 = false;
	bool run_ch1 = false;
	bool run_ch2 = false;

	volatile channel_t * channels_to_run = &dds_controller.active_channels;

	switch (*channels_to_run)
	{
		// NO CHANNEL MUST RUN
		case CHANNEL__NO_CHANNEL:
		{
			return;
			break;
		}

		// ONLY CHANNEL 1 MUST RUN
		case CHANNEL__CH1:
		{
			uint32_t old_ch1 = dds_controller.ch1.dds.accumulator;
			dds_controller.ch1.dds.accumulator += dds_controller.ch1.dds.increment;

			run_ch1 = dds_controller.ch1.dds.accumulator < old_ch1;

			if (run_ch1)   // overflow
			{
				step_motor(CHANNEL__CH1);            // Run
				dds_controller.ch1.steps_done++;     // Update steps done

				stop_ch1 = dds_controller.ch1.steps_done >= dds_controller.ch1.steps_target;

				if (stop_ch1)
					*channels_to_run = CHANNEL__NO_CHANNEL;
			}

			break;
		}

		// ONLY CHANNEL 2 MUST RUN
		case CHANNEL__CH2:
		{
			uint32_t old_ch2 = dds_controller.ch2.dds.accumulator;
			dds_controller.ch2.dds.accumulator += dds_controller.ch2.dds.increment;

			run_ch2 = dds_controller.ch2.dds.accumulator < old_ch2;

			if(run_ch2)   // overflow
			{
				step_motor(CHANNEL__CH2);            // Run
				dds_controller.ch2.steps_done++;     // Update steps done

				stop_ch2 = dds_controller.ch2.steps_done >= dds_controller.ch2.steps_target;

				if (stop_ch2)
					*channels_to_run = CHANNEL__NO_CHANNEL;
			}

			break;
		}

		// BOTH CHANNEL 1 AND CHANNEL 2 MUST RUN
		case CHANNEL__CH1_AND_CH2:
		{
			uint32_t old_ch1 = dds_controller.ch1.dds.accumulator;
			dds_controller.ch1.dds.accumulator += dds_controller.ch1.dds.increment;

			uint32_t old_ch2 = dds_controller.ch2.dds.accumulator;
			dds_controller.ch2.dds.accumulator += dds_controller.ch2.dds.increment;

			run_ch1 = dds_controller.ch1.dds.accumulator < old_ch1;
			run_ch2 = dds_controller.ch2.dds.accumulator < old_ch2;

			if (run_ch1 && run_ch2)   // overflow
			{
				step_motor(CHANNEL__CH1_AND_CH2);    // Run
				dds_controller.ch1.steps_done++;     // Update steps done
				dds_controller.ch2.steps_done++;     // Update steps done

				stop_ch1 = dds_controller.ch1.steps_done >= dds_controller.ch1.steps_target;
				stop_ch2 = dds_controller.ch2.steps_done >= dds_controller.ch2.steps_target;
			}
			else if (run_ch1)
			{
				step_motor(CHANNEL__CH1);            // Run
				dds_controller.ch1.steps_done++;     // Update steps done

				stop_ch1 = dds_controller.ch1.steps_done >= dds_controller.ch1.steps_target;
			}
			else if (run_ch2)
			{
				step_motor(CHANNEL__CH2);            // Run
				dds_controller.ch2.steps_done++;     // Update steps done

				stop_ch2 = dds_controller.ch2.steps_done >= dds_controller.ch2.steps_target;
			}

			if (stop_ch1 && stop_ch2)
				*channels_to_run = CHANNEL__NO_CHANNEL;
			else if (stop_ch1)
				*channels_to_run = CHANNEL__CH2;
			else if (stop_ch2)
				*channels_to_run = CHANNEL__CH1;

			break;
		}

		default:
			break;

	}

	// SEND STOP COMMAND
	if (stop_ch1 && stop_ch2)
	{
		dds_controller.ch1.dds.accumulator = 0;
		dds_controller.ch1.steps_done      = 0;

		dds_controller.ch2.dds.accumulator = 0;
		dds_controller.ch2.steps_done      = 0;

		osThreadFlagsSet(motor_control_task_handle, 0x08);
	}
	else if (stop_ch1)
	{
		dds_controller.ch1.dds.accumulator = 0;
		dds_controller.ch1.steps_done      = 0;

		osThreadFlagsSet(motor_control_task_handle, 0x02);
	}
	else if (stop_ch2)
	{
		dds_controller.ch2.dds.accumulator = 0;
		dds_controller.ch2.steps_done      = 0;

		osThreadFlagsSet(motor_control_task_handle, 0x04);
	}
}



#ifdef __cplusplus
}
#endif
#endif /* INCLUDE_MOTOR_CONTROL_MOTOR_CONTROL_H_ */
