/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
  * Date: December, 2025
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"
#include "cmsis_os.h"
#include "core_cm7.h"


/* Private defines -----------------------------------------------------------*/


/* =========================================
 *    PINS
 * ========================================= */

/* DISPLAY LCD ------------------------------*/

#define LCD_SDI_Pin GPIO_PIN_12
#define LCD_SDI_Port GPIOC

#define LCD_SCK_Pin GPIO_PIN_10
#define LCD_SCK_Port GPIOC

#define LCD_CS_Pin GPIO_PIN_9
#define LCD_CS_GPIO_Port GPIOG

#define LCD_DCX_Pin GPIO_PIN_2
#define LCD_DCX_GPIO_Port GPIOD

#define LCD_RESET_Pin GPIO_PIN_5
#define LCD_RESET_GPIO_Port GPIOD


/* TOUCH ------------------------------------*/

#define TOUCH_SCK_Pin GPIO_PIN_5
#define TOUCH_SCK_GPIO_Port GPIOA

#define TOUCH_SDO_Pin GPIO_PIN_6
#define TOUCH_SDO_GPIO_Port GPIOA

#define TOUCH_SDI_Pin GPIO_PIN_7
#define TOUCH_SDI_GPIO_Port GPIOA

#define TOUCH_CS_Pin GPIO_PIN_5
#define TOUCH_CS_GPIO_Port GPIOE

#define TOUCH_IRQ_Pin GPIO_PIN_5
#define TOUCH_IRQ_GPIO_Port GPIOC
#define TOUCH_IRQ_EXTI_IRQn EXTI9_5_IRQn


/* MOTORS -----------------------------------*/

// CHANNEL 1
#define CH1_STEP_Pin GPIO_PIN_7
#define CH1_STEP_GPIO_Port GPIOD
#define CH1_DIR_Pin GPIO_PIN_14
#define CH1_DIR_GPIO_Port GPIOB

#define CH1_EN_Pin GPIO_PIN_1
#define CH1_EN_GPIO_Port GPIOA

#define CH1_M0_Pin GPIO_PIN_4
#define CH1_M0_GPIO_Port GPIOC
#define CH1_M1_Pin GPIO_PIN_11
#define CH1_M1_GPIO_Port GPIOG
#define CH1_M2_Pin GPIO_PIN_3
#define CH1_M2_GPIO_Port GPIOB

// CHANNEL 2
#define CH2_STEP_Pin GPIO_PIN_6
#define CH2_STEP_GPIO_Port GPIOD
#define CH2_DIR_Pin GPIO_PIN_15
#define CH2_DIR_GPIO_Port GPIOB

#define CH2_EN_Pin GPIO_PIN_1
#define CH2_EN_GPIO_Port GPIOC

#define CH2_M0_Pin GPIO_PIN_13
#define CH2_M0_GPIO_Port GPIOG
#define CH2_M1_Pin GPIO_PIN_14
#define CH2_M1_GPIO_Port GPIOG
#define CH2_M2_Pin GPIO_PIN_4
#define CH2_M2_GPIO_Port GPIOB


/* =========================================
 *    LVGL
 * ========================================= */

// ILI9341 driver callbacks
#define  BUS_SPI3_POLL_TIMEOUT  0x1000U

// Display params
#define  LCD_H_RES  240
#define  LCD_V_RES  320


/* =========================================
 *    MECANIC SYSTEM
 * ========================================= */

#define LEAD_SCREW_PITCH 2

#define MAX_MOTOR_STEP_PER_SECOND 500



/* Debug defines -------------------------------------------------------------*/

#define DEBUG_TOUCH 0
#define CALIBRATE_TOUCH 0


#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
