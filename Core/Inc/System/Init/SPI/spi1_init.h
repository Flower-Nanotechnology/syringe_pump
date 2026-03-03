/*
 ******************************************************************************
 * @file           : spi1_init.h
 * @brief          : Function prototype of wrapper to init SPI1
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */

#ifndef INC_SYSTEM_INIT_SPI1_INIT_H_
#define INC_SYSTEM_INIT_SPI1_INIT_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <stm32h7xx_hal.h>


/* Public variables ----------------------------------------------------------*/
extern SPI_HandleTypeDef hspi1;  // TOUCH


/* Public functions prototypes -----------------------------------------------*/
void spi1_init_wrapper(void);


#ifdef __cplusplus
}
#endif

#endif /* INC_SYSTEM_INIT_SPI1_INIT_H_ */

