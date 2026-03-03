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

#include <stm32h7xx_hal.h>
#include <type_defines.h>


/* Public functions ----------------------------------------------------------*/

void constant_move(channel_t channel, channel_state_t state);
void set_microstep_drv8825(channel_t channel, microstep_t step);
int set_microstep(channel_t channel, double flow_rate_ml_per_min, double k_full_mode);
void motor_apply_pps(TIM_HandleTypeDef * htim, uint16_t channel, int pps, microstep_t mstep);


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


#ifdef __cplusplus
}
#endif
#endif /* INCLUDE_MOTOR_CONTROL_MOTOR_CONTROL_H_ */
