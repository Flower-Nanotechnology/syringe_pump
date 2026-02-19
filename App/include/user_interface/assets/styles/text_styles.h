/*
 ******************************************************************************
 * @file           : text_styles.h
 * @brief          : Text styles
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_ASSETS_STYLES_TEXT_STYLES_H_
#define INCLUDE_USER_INTERFACE_ASSETS_STYLES_TEXT_STYLES_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported variables --------------------------------------------------------*/
extern lv_style_t black_text_style;
extern lv_style_t white_text_style;
extern lv_style_t red_text_style;


/* Exported function prototypes ----------------------------------------------*/
void text_styles_init(void);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_ASSETS_STYLES_TEXT_STYLES_H_ */
