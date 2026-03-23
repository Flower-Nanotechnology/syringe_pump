/*
 ******************************************************************************
 * @file           : main_screen_microfluidics_mode.h
 * @brief          : Main screen creation, stylization and load functions
 *                   MODE: Microfluidics
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2026
 *
 ******************************************************************************
 */


#ifndef INCLUDE_USER_INTERFACE_SCREENS_MICROFLUIDICS_MAIN_SCREEN_MICROFLUIDICS_MODE_H_
#define INCLUDE_USER_INTERFACE_SCREENS_MICROFLUIDICS_MAIN_SCREEN_MICROFLUIDICS_MODE_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported functions prototypes ---------------------------------------------*/
void main_screen_create__microfluidics_mode__(void);
void main_screen_load__microfluidics_mode__(int selected_setting_option);

void run_btn_set_stop__microfluidics(void);

#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_SCREENS_MICROFLUIDICS_MAIN_SCREEN_MICROFLUIDICS_MODE_H_ */
