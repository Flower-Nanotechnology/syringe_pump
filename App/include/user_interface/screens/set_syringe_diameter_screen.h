/*
 ******************************************************************************
 * @file           : set_syringe_diamter_screen.h
 * @brief          : Set syringe_diamter screen creation, stylization and
 *                   load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */

#ifndef INCLUDE_SCREENS_SET_SYRINGE_DIAMETER_SCREEN_H_
#define INCLUDE_SCREENS_SET_SYRINGE_DIAMETER_SCREEN_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported functions prototypes ---------------------------------------------*/
void set_syringe_diameter_screen_create(void);
void set_syringe_diameter_screen_load(int selected_channel);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SCREENS_SET_SYRINGE_DIAMETER_SCREEN_H_ */
