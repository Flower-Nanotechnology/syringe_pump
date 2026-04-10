/*
 ******************************************************************************
 * @file           : styles_auxiliary_functions.h
 * @brief          : Auxiliary functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_ASSETS_STYLES_STYLES_AUXILIARY_FUNCTIONS_H_
#define INCLUDE_USER_INTERFACE_ASSETS_STYLES_STYLES_AUXILIARY_FUNCTIONS_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported function prototypes ----------------------------------------------*/
void add_bg_color_to_style(lv_style_t * style, lv_color_t color);
void remove_btn_style_properties(lv_style_t * style);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_ASSETS_STYLES_STYLES_AUXILIARY_FUNCTIONS_H_ */
