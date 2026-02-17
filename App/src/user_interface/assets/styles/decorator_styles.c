/*
 ******************************************************************************
 * @file           : decorator_styles.c
 * @brief          : Pre-defined style init function
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "decorator_styles.h"

#include "colors.h"


/* Private variables ---------------------------------------------------------*/
lv_style_t line_style;


/* Private function prototypes -----------------------------------------------*/
static void line_style_init(void);





void decorator_styles_init(void)
{
	line_style_init();
}






static void line_style_init(void)
{
	lv_style_init(&line_style);
	lv_style_set_bg_color(&line_style, lv_color_black());
	lv_style_set_bg_opa(&line_style, LV_OPA_COVER);
}
