/*
 ******************************************************************************
 * @file           : spi3_init.h
 * @brief          : Function prototype of wrapper to init SPI3
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */

#ifndef INC_SYSTEM_INIT_SPI3_INIT_H_
#define INC_SYSTEM_INIT_SPI3_INIT_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <stm32h7xx_hal.h>


/* Public variables ----------------------------------------------------------*/
extern SPI_HandleTypeDef hspi3;              // LCD
extern DMA_HandleTypeDef hdma_spi3_tx;


/* Public functions prototypes -----------------------------------------------*/
void spi3_init_wrapper(void);


#ifdef __cplusplus
}
#endif

#endif /* INC_SYSTEM_INIT_SPI3_INIT_H_ */

