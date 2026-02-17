/*
 ******************************************************************************
 * @file           : fonts_config.h
 * @brief          : Fonts configuration
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_ASSETS_FONTS_FONTS_CONFIG_H_
#define INCLUDE_USER_INTERFACE_ASSETS_FONTS_FONTS_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Macros --------------------------------------------------------------------*/

// MONTSERRAT BOLD
#define LV_FONT_MONTSERRAT_BOLD_10 1
#define LV_FONT_MONTSERRAT_BOLD_12 1
#define LV_FONT_MONTSERRAT_BOLD_14 1
#define LV_FONT_MONTSERRAT_BOLD_16 0
#define LV_FONT_MONTSERRAT_BOLD_18 0
#define LV_FONT_MONTSERRAT_BOLD_20 0
#define LV_FONT_MONTSERRAT_BOLD_22 0
#define LV_FONT_MONTSERRAT_BOLD_24 0

// MONTSERRAT SEMIBOLD
#define LV_FONT_MONTSERRAT_SEMIBOLD_10 0
#define LV_FONT_MONTSERRAT_SEMIBOLD_12 0
#define LV_FONT_MONTSERRAT_SEMIBOLD_14 1
#define LV_FONT_MONTSERRAT_SEMIBOLD_16 0
#define LV_FONT_MONTSERRAT_SEMIBOLD_18 0
#define LV_FONT_MONTSERRAT_SEMIBOLD_20 0
#define LV_FONT_MONTSERRAT_SEMIBOLD_22 0
#define LV_FONT_MONTSERRAT_SEMIBOLD_24 0


/* Exported variables --------------------------------------------------------*/

// MONTSERRAT BOLD
#if LV_FONT_MONTSERRAT_BOLD_10
	extern const lv_font_t lv_font_montserrat_bold_10;
#endif

#if LV_FONT_MONTSERRAT_BOLD_12
	extern const lv_font_t lv_font_montserrat_bold_12;
#endif

#if LV_FONT_MONTSERRAT_BOLD_14
	extern const lv_font_t lv_font_montserrat_bold_14;
#endif

#if LV_FONT_MONTSERRAT_BOLD_16
	extern const lv_font_t lv_font_montserrat_bold_16;
#endif

#if LV_FONT_MONTSERRAT_BOLD_18
	extern const lv_font_t lv_font_montserrat_bold_18;
#endif

#if LV_FONT_MONTSERRAT_BOLD_20
	extern const lv_font_t lv_font_montserrat_bold_20;
#endif

#if LV_FONT_MONTSERRAT_BOLD_22
	extern const lv_font_t lv_font_montserrat_bold_22;
#endif

#if LV_FONT_MONTSERRAT_BOLD_24
	extern const lv_font_t lv_font_montserrat_bold_24;
#endif


// MONTSERRAT SEMIBOLD
#if LV_FONT_MONTSERRAT_SEMIBOLD_10
	extern const lv_font_t lv_font_montserrat_semibold_10;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_12
	extern const lv_font_t lv_font_montserrat_semibold_12;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_14
	extern const lv_font_t lv_font_montserrat_semibold_14;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_16
	extern const lv_font_t lv_font_montserrat_semibold_16;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_18
	extern const lv_font_t lv_font_montserrat_semibold_18;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_20
	extern const lv_font_t lv_font_montserrat_semibold_20;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_2
	extern const lv_font_t lv_font_montserrat_semibold_22;
#endif

#if LV_FONT_MONTSERRAT_SEMIBOLD_24
	extern const lv_font_t lv_font_montserrat_semibold_24;
#endif


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_ASSETS_FONTS_FONTS_CONFIG_H_ */
