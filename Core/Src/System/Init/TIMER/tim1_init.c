/**
  ******************************************************************************
  * @file           : tim11_init.c
  * @brief          : TIM1 Init function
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
  *        Date: March, 2026
  *
  ******************************************************************************
  */


/* Includes ------------------------------------------------------------------*/
#include <tim1_init.h>

/* Private includes ----------------------------------------------------------*/
#include <stm32h7xx_hal.h>
#include <error_handler.h>
#include <stm32h7xx_hal_msp.h>


/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;


/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{
	  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
	  TIM_MasterConfigTypeDef sMasterConfig = {0};

	  htim1.Instance = TIM1;
	  htim1.Init.Prescaler = 239;
	  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
	  htim1.Init.Period = 49;
	  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	  htim1.Init.RepetitionCounter = 0;
	  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

	  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
	    Error_Handler();

	  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
	  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
	    Error_Handler();

	  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
	  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
	    Error_Handler();
}


/**
 * @brief User-level wrapper for CubeMX-generated TIM1 init.
 */
void tim1_init_wrapper(void)
{
	MX_TIM1_Init();

	// Limpa qualquer sujeira nas flags de interrupção
	__HAL_TIM_CLEAR_IT(&htim1, TIM_IT_UPDATE);

	// Força a atualização dos registros (Importante para TIM1!)
	HAL_TIM_GenerateEvent(&htim1, TIM_EVENTSOURCE_UPDATE);
	HAL_TIM_Base_Start_IT(&htim1);
}
