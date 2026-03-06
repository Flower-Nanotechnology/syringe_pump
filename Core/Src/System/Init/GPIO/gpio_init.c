/**
  ******************************************************************************
  * @file           : gpio_init.c
  * @brief          : GPIO init function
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


/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	// GPIO Ports Clock Enable
	__HAL_RCC_GPIOA_CLK_ENABLE(); // A
	__HAL_RCC_GPIOB_CLK_ENABLE(); // B
	__HAL_RCC_GPIOC_CLK_ENABLE(); // C
	__HAL_RCC_GPIOD_CLK_ENABLE(); // D
	__HAL_RCC_GPIOE_CLK_ENABLE(); // E
	__HAL_RCC_GPIOG_CLK_ENABLE(); // G

	/* =========================================
	 *    DISPLAY LCD
	 * ========================================= */

	// Configure GPIO pin Output Level
	HAL_GPIO_WritePin(GPIOD, LCD_DCX_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, LCD_RESET_Pin, GPIO_PIN_SET);

	// Configure GPIO pin Output Level
	HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_RESET);

	// Configure GPIO pin : LCD_DCX_Pin
	GPIO_InitStruct = (GPIO_InitTypeDef){
		.Pin = LCD_DCX_Pin,
		.Mode = GPIO_MODE_OUTPUT_PP,
		.Pull = GPIO_NOPULL,
		.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
	};
	HAL_GPIO_Init(LCD_DCX_GPIO_Port, &GPIO_InitStruct);

	// Configure GPIO pin : LCD_RESET_Pin
	GPIO_InitStruct = (GPIO_InitTypeDef){
		.Pin = LCD_RESET_Pin,
		.Mode = GPIO_MODE_OUTPUT_PP,
		.Pull = GPIO_PULLUP,
		.Speed = GPIO_SPEED_FREQ_LOW,
	};
	HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

	// Configure GPIO pin : LCD_CS_Pin
	GPIO_InitStruct = (GPIO_InitTypeDef){
		.Pin = LCD_CS_Pin,
		.Mode = GPIO_MODE_OUTPUT_PP,
		.Pull = GPIO_PULLUP,
		.Speed = GPIO_SPEED_FREQ_VERY_HIGH,
	};
	HAL_GPIO_Init(LCD_CS_GPIO_Port, &GPIO_InitStruct);


	/* =========================================
	 *    TOUCH
	 * ========================================= */

	// Configure GPIO pin Output Level
	HAL_GPIO_WritePin(GPIOE, TOUCH_CS_Pin, GPIO_PIN_SET);

	// Configure GPIO pin : TOUCH_CS_Pin
	GPIO_InitStruct = (GPIO_InitTypeDef){
		.Pin = TOUCH_CS_Pin,
		.Mode = GPIO_MODE_OUTPUT_PP,
		.Pull = GPIO_PULLUP,
		.Speed = GPIO_SPEED_FREQ_LOW,
	};
	HAL_GPIO_Init(TOUCH_CS_GPIO_Port, &GPIO_InitStruct);


	// Configure GPIO pin : TOUCH_IRQ_Pin
	GPIO_InitStruct = (GPIO_InitTypeDef){
		.Pin = TOUCH_IRQ_Pin,
		.Mode = GPIO_MODE_IT_FALLING,
		.Pull = GPIO_PULLUP,
	};
	HAL_GPIO_Init(TOUCH_IRQ_GPIO_Port, &GPIO_InitStruct);


	HAL_NVIC_SetPriority(TOUCH_IRQ_EXTI_IRQn, 5, 0);
	HAL_NVIC_EnableIRQ(TOUCH_IRQ_EXTI_IRQn);


	/* =========================================
	 *    MOTORS
	 * ========================================= */

	// Configure GPIO pin Output Level
	HAL_GPIO_WritePin(CH1_M0_GPIO_Port, CH1_M0_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, CH2_DIR_Pin|CH1_DIR_Pin|CH1_M2_Pin|CH2_M2_Pin|CH1_STEP_Pin|CH2_STEP_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOG, CH1_M1_Pin|CH2_M0_Pin|CH2_M1_Pin, GPIO_PIN_RESET);

	// Configure GPIO pin : CH1_M0_Pin
	GPIO_InitStruct.Pin = CH1_M0_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(CH1_M0_GPIO_Port, &GPIO_InitStruct);

	// Configure GPIO pins : CH2_DIR_Pin, CH1_DIR_Pin, CH1_M2_Pin, CH2_M2_Pin
	GPIO_InitStruct.Pin = CH2_DIR_Pin|CH1_DIR_Pin|CH1_M2_Pin|CH2_M2_Pin|CH1_STEP_Pin|CH2_STEP_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	// Configure GPIO pins : CH1_M1_Pin CH2_M0_Pin CH2_M1_Pin
	GPIO_InitStruct.Pin = CH1_M1_Pin|CH2_M0_Pin|CH2_M1_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
}


/**
 * @brief User-level wrapper for CubeMX-generated GPIO init.
 */
void gpio_init_wrapper(void)
{
	return MX_GPIO_Init();
}

