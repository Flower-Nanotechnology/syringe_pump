/*
 ******************************************************************************
 * @file           : set_flow_rate_params_screen.h
 * @brief          : Select microfluidics param to set screen creation,
 *                   stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_SCREENS_MICROFLUIDICS_SET_FLOW_RATE_PARAMS_SCREEN_H_
#define INCLUDE_USER_INTERFACE_SCREENS_MICROFLUIDICS_SET_FLOW_RATE_PARAMS_SCREEN_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported functions prototypes ---------------------------------------------*/
void set_flow_rate_params_screen_create(void);
void set_flow_rate_params_screen_load(int selected_setting_option);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_SCREENS_MICROFLUIDICS_SET_FLOW_RATE_PARAMS_SCREEN_H_ */
