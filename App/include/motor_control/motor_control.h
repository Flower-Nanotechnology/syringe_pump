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


/* Public functions ----------------------------------------------------------*/

void constant_move(channel_t channel, channel_state_t state);
void set_microstep_drv8825(channel_t channel, microstep_t step);
int set_microstep(channel_t channel, double pps_full);
void motor_apply_pps(TIM_HandleTypeDef * htim, uint16_t channel, double pps_micro);



void Pump_Manual_Move(bool forward);
void Pump_Stop(void) ;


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

//    double target_volume_ml;
//    double pumped_volume_ml;
//
//    double volumetric_gain_ml_per_step;

    uint32_t steps_target;
    uint32_t steps_done;

    bool running;

} pump_channel_t;


/* Public variables ----------------------------------------------------------*/

extern volatile pump_channel_t pump_ch1;
extern volatile pump_channel_t pump_ch2;


/* Private inline functions --------------------------------------------------*/

// Delay bloqueante de alta precisão (em ciclos de clock)
static inline void delay_us_dwt(uint32_t us)
{
    uint32_t startTick = DWT->CYCCNT;
    uint32_t delayTicks = us * (SystemCoreClock / 1000000);
    while ((DWT->CYCCNT - startTick) < delayTicks);
}

static inline void step_motor(channel_t channel)
{
	switch (channel)
	{
		case CHANNEL__CH1:
		{
//			HAL_GPIO_WritePin(CH2_STEP_GPIO_Port, CH2_STEP_Pin, GPIO_PIN_SET);
			CH1_STEP_GPIO_Port->BSRR = (uint32_t)CH1_STEP_Pin;
			delay_us_dwt(2);
			CH1_STEP_GPIO_Port->BSRR = (uint32_t)CH1_STEP_Pin << 16;
			break;
		}

		case CHANNEL__CH2:
		{
			CH2_STEP_GPIO_Port->BSRR = (uint32_t)CH2_STEP_Pin;
			delay_us_dwt(2);
			CH2_STEP_GPIO_Port->BSRR = (uint32_t)CH2_STEP_Pin << 16;
			break;
		}

		default:
			break;
	}
}



static inline void dds_update(volatile pump_channel_t *pump_channel, channel_t channel)
{
    if(!pump_channel->running)
    {
        pump_channel->dds.accumulator = 0;
        return;
    }


    uint32_t old = pump_channel->dds.accumulator;

    pump_channel->dds.accumulator += pump_channel->dds.increment;

    if(pump_channel->dds.accumulator < old)   // overflow
    {
		HAL_GPIO_WritePin(CH2_STEP_GPIO_Port, CH2_STEP_Pin, GPIO_PIN_SET);
        step_motor(channel);

        pump_channel->steps_done++;

        if(pump_channel->steps_done >= pump_channel->steps_target)
        {
            pump_channel->dds.accumulator = 0;
            pump_channel->running = false;
        }
    }
}



#ifdef __cplusplus
}
#endif
#endif /* INCLUDE_MOTOR_CONTROL_MOTOR_CONTROL_H_ */
