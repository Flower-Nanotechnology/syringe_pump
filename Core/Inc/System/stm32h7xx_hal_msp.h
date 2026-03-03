/*
 ******************************************************************************
 * @file           : stm32h7xx_hal_msp.h
 * @brief          : HAL MSP
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */

#ifndef INC_SYSTEM_STM32H7XX_HAL_MSP_H_
#define INC_SYSTEM_STM32H7XX_HAL_MSP_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <stm32h7xx_hal.h>


/* Public functions prototypes -----------------------------------------------*/
void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);


#ifdef __cplusplus
}
#endif

#endif /* INC_SYSTEM_STM32H7XX_HAL_MSP_H_ */
