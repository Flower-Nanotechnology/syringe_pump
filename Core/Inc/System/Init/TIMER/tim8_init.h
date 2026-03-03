/*
 ******************************************************************************
 * @file           : tim8_init.h
 * @brief          : Function prototype of wrapper to init TIM8
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */

#ifndef INC_SYSTEM_INIT_TIMER_TIM8_INIT_H_
#define INC_SYSTEM_INIT_TIMER_TIM8_INIT_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <stm32h7xx_hal.h>


/* Public variables ----------------------------------------------------------*/
extern TIM_HandleTypeDef htim8;


/* Public functions prototypes -----------------------------------------------*/
void tim8_init_wrapper(void);


#ifdef __cplusplus
}
#endif

#endif /* INC_SYSTEM_INIT_TIMER_TIM8_INIT_H_ */
