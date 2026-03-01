/*
 ******************************************************************************
 * @file           : main_screen_injection_mode.h
 * @brief          : Main screen creation, stylization and load functions
 *                   MODE: Injection
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2026
 *
 ******************************************************************************
 */


#ifndef INCLUDE_SCREENS_MAIN_SCREEN_INJECTION_MODE_H_
#define INCLUDE_SCREENS_MAIN_SCREEN_INJECTION_MODE_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"
#include "type_defines.h"


/* Exported functions prototypes ---------------------------------------------*/
void main_screen_create__injection_mode__(void);
void main_screen_load__injection_mode__(int selected_setting_option);


//// SETTINGS BLOCK
//void ui_update_ch1_run_btn_icon_settings(int state);
//void ui_update_ch2_run_btn_icon_settings(int state);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SCREENS_MAIN_SCREEN_INJECTION_MODE_H_ */
