/*
 ******************************************************************************
 * @file           : decorator_styles.h
 * @brief          : Decorator styles
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_ASSETS_STYLES_DECORATOR_STYLES_H_
#define INCLUDE_USER_INTERFACE_ASSETS_STYLES_DECORATOR_STYLES_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Exported variables --------------------------------------------------------*/
extern lv_style_t line_style;


/* Exported function prototypes ----------------------------------------------*/
void decorator_styles_init(void);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_ASSETS_STYLES_DECORATOR_STYLES_H_ */
