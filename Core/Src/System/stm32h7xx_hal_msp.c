/**
  ******************************************************************************
  * @file         stm32h7xx_hal_msp.c
  * @brief        This file provides code for the MSP Initialization
  *               and de-Initialization codes.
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
  *        Date: December, 2025
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <main.h>
#include <error_handler.h>


/* External variables --------------------------------------------------------*/
extern DMA_HandleTypeDef hdma_spi3_tx;


/**
  * Initializes the Global MSP.
  */
void HAL_MspInit(void)
{
	__HAL_RCC_SYSCFG_CLK_ENABLE();

	// System interrupt init
	// PendSV_IRQn interrupt configuration
	HAL_NVIC_SetPriority(PendSV_IRQn, 15, 0);
}



/* =========================================
 *    SPI
 * ========================================= */

/**
  * @brief SPI MSP Initialization
  * This function configures the hardware resources
  * @param hspi: SPI handle pointer
  * @retval None
  */
void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

	if(hspi->Instance==SPI1)
	{
		// Initializes the peripherals clock
		PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SPI1;
		PeriphClkInitStruct.Spi123ClockSelection = RCC_SPI123CLKSOURCE_PLL;

		if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
		{
		  Error_Handler();
		}

		// Peripheral clock enable
		__HAL_RCC_SPI1_CLK_ENABLE();
		__HAL_RCC_GPIOA_CLK_ENABLE();


		// SPI3 GPIO Configuration
		//     PA5 ------> SPI1_SCK
		GPIO_InitStruct = (GPIO_InitTypeDef) {
			.Pin = TOUCH_SCK_Pin,
			.Mode = GPIO_MODE_AF_PP,
			.Pull = GPIO_PULLDOWN,
			.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
			.Alternate = GPIO_AF5_SPI1,
		};
		HAL_GPIO_Init(TOUCH_SCK_GPIO_Port, &GPIO_InitStruct);

		// SPI3 GPIO Configuration
		//     PA6 ------> SPI1_MISO
		GPIO_InitStruct = (GPIO_InitTypeDef) {
			.Pin = TOUCH_SDO_Pin,
			.Mode = GPIO_MODE_AF_PP,
			.Pull = GPIO_NOPULL,
			.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
			.Alternate = GPIO_AF5_SPI1,
		};
		HAL_GPIO_Init(TOUCH_SDO_GPIO_Port, &GPIO_InitStruct);

		// SPI3 GPIO Configuration
		//     PA7 ------> SPI1_MOSI
		GPIO_InitStruct = (GPIO_InitTypeDef) {
			.Pin = TOUCH_SDI_Pin,
			.Mode = GPIO_MODE_AF_PP,
			.Pull = GPIO_PULLUP,
			.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
			.Alternate = GPIO_AF5_SPI1,
		};
		HAL_GPIO_Init(TOUCH_SDI_GPIO_Port, &GPIO_InitStruct);
	}

	if(hspi->Instance==SPI3)
	{
		// Initializes the peripherals clock
		PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SPI3;
		PeriphClkInitStruct.Spi123ClockSelection = RCC_SPI123CLKSOURCE_PLL;

		if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
		{
			Error_Handler();
		}

		// Peripheral clock enable
		__HAL_RCC_SPI3_CLK_ENABLE();
		__HAL_RCC_GPIOC_CLK_ENABLE();


		// SPI3 GPIO Configuration
		//     PC10 ------> SPI3_SCK
		GPIO_InitStruct = (GPIO_InitTypeDef) {
			.Pin = LCD_SCK_Pin,
			.Mode = GPIO_MODE_AF_PP,
			.Pull = GPIO_PULLDOWN,
			.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
			.Alternate = GPIO_AF6_SPI3
		};
		HAL_GPIO_Init(LCD_SCK_Port, &GPIO_InitStruct);

		// SPI3 GPIO Configuration
		//     PC12 ------> SPI3_MOSI
		GPIO_InitStruct = (GPIO_InitTypeDef) {
			.Pin = LCD_SDI_Pin,
			.Mode = GPIO_MODE_AF_PP,
			.Pull = GPIO_PULLUP,
			.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
			.Alternate = GPIO_AF6_SPI3
		};
		HAL_GPIO_Init(LCD_SDI_Port, &GPIO_InitStruct);


		// SPI3 DMA Init: SPI3_TX Init
		hdma_spi3_tx.Instance = DMA1_Stream0;
		hdma_spi3_tx.Init.Request = DMA_REQUEST_SPI3_TX;
		hdma_spi3_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
		hdma_spi3_tx.Init.PeriphInc = DMA_PINC_DISABLE;
		hdma_spi3_tx.Init.MemInc = DMA_MINC_ENABLE;
		hdma_spi3_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
		hdma_spi3_tx.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
		hdma_spi3_tx.Init.Mode = DMA_NORMAL;
		hdma_spi3_tx.Init.Priority = DMA_PRIORITY_MEDIUM;
		hdma_spi3_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;

		if (HAL_DMA_Init(&hdma_spi3_tx) != HAL_OK)
		{
			Error_Handler();
		}

		__HAL_LINKDMA(hspi,hdmatx,hdma_spi3_tx);

		// SPI3 interrupt Init
		HAL_NVIC_SetPriority(SPI3_IRQn, 5, 0);
		HAL_NVIC_EnableIRQ(SPI3_IRQn);
	}
}



/**
  * @brief SPI MSP De-Initialization
  * This function freeze the hardware resources used
  * @param hspi: SPI handle pointer
  * @retval None
  */
void HAL_SPI_MspDeInit(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance==SPI1)
	{
		// Peripheral clock disable
		__HAL_RCC_SPI1_CLK_DISABLE();

		//	PA5  ------> SPI1_SCK
		HAL_GPIO_DeInit(GPIOA, TOUCH_SCK_Pin);

		//	PA6  ------> SPI1_MISO
		HAL_GPIO_DeInit(GPIOA, TOUCH_SDO_Pin);

		//	PA7  ------> SPI1_MOSI
		HAL_GPIO_DeInit(GPIOA, TOUCH_SDI_Pin);
	}

	if(hspi->Instance==SPI3)
	{
		// Peripheral clock disable
		__HAL_RCC_SPI3_CLK_DISABLE();

		//	PC12  ------> SPI3_MOSI
		HAL_GPIO_DeInit(LCD_SDI_Port, LCD_SDI_Pin);

		//	PC10 ------> SPI3_SCK
		HAL_GPIO_DeInit(LCD_SCK_Port, LCD_SCK_Pin);

	    // SPI3 DMA DeInit
	    HAL_DMA_DeInit(hspi->hdmatx);

	    // SPI3 interrupt DeInit
	    HAL_NVIC_DisableIRQ(SPI3_IRQn);
	}
}




/* =========================================
 *    TIMER
 * ========================================= */

/**
  * @brief TIM_Base MSP Initialization
  * This function configures the hardware resources used in this example
  * @param htim_base: TIM_Base handle pointer
  * @retval None
  */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* htim_base)
{
	if(htim_base->Instance==TIM1)
	{
		// Peripheral clock enable
		__HAL_RCC_TIM1_CLK_ENABLE();

		// TIM1 interrupt Init
		HAL_NVIC_SetPriority(TIM1_UP_IRQn, 5, 0);
		HAL_NVIC_EnableIRQ(TIM1_UP_IRQn);
	}

	if(htim_base->Instance==TIM8)
	{
		// Peripheral clock enable
		__HAL_RCC_TIM8_CLK_ENABLE();

		// TIM8 interrupt Init
		HAL_NVIC_SetPriority(TIM8_UP_TIM13_IRQn, 5, 0);
		HAL_NVIC_EnableIRQ(TIM8_UP_TIM13_IRQn);
	}
}

void HAL_TIM_MspPostInit(TIM_HandleTypeDef* htim)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	if(htim->Instance==TIM1)
	{
		__HAL_RCC_GPIOA_CLK_ENABLE();

		//	PA9  ------> TIM1_CH2
		GPIO_InitStruct.Pin = CH1_STEP_Pin;
		GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF1_TIM1;
		HAL_GPIO_Init(CH1_STEP_GPIO_Port, &GPIO_InitStruct);
	}

	else if(htim->Instance==TIM8)
	{
		__HAL_RCC_GPIOC_CLK_ENABLE();

		//	PC8  ------> TIM8_CH3
		GPIO_InitStruct.Pin = CH2_STEP_Pin;
		GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
		GPIO_InitStruct.Alternate = GPIO_AF3_TIM8;
		HAL_GPIO_Init(CH2_STEP_GPIO_Port, &GPIO_InitStruct);
	}
}


/**
  * @brief TIM_Base MSP De-Initialization
  * This function freeze the hardware resources used in this example
  * @param htim_base: TIM_Base handle pointer
  * @retval None
  */
void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* htim_base)
{
	if(htim_base->Instance==TIM1)
	{
		// Peripheral clock disable
		__HAL_RCC_TIM1_CLK_DISABLE();

		// TIM1 interrupt DeInit
		HAL_NVIC_DisableIRQ(TIM1_UP_IRQn);
	}

	if(htim_base->Instance==TIM8)
	{
		// Peripheral clock disable
		__HAL_RCC_TIM8_CLK_DISABLE();

		// TIM8 interrupt DeInit
		HAL_NVIC_DisableIRQ(TIM8_UP_TIM13_IRQn);
	}
}
