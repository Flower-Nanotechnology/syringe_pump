/*
 ******************************************************************************
 * @file           : solid_color_bg_styles.h
 * @brief          : Solid color background styles
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_ASSETS_STYLES_SOLID_COLOR_BG_STYLES_H_
#define INCLUDE_USER_INTERFACE_ASSETS_STYLES_SOLID_COLOR_BG_STYLES_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported variables --------------------------------------------------------*/
extern lv_style_t black_bg_style;
extern lv_style_t white_bg_style;
extern lv_style_t primary_blue_bg_style;
extern lv_style_t secondary_blue_bg_style;
extern lv_style_t primary_grey_bg_style;
extern lv_style_t secondary_grey_bg_style;
extern lv_style_t red_bg_style;
extern lv_style_t green_bg_style;

extern lv_style_t transp_bg_style;


/* Exported function prototypes ----------------------------------------------*/
void solid_color_bg_styles_init(void);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_ASSETS_STYLES_SOLID_COLOR_BG_STYLES_H_ */
