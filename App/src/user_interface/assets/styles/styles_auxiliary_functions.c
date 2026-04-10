/*
 ******************************************************************************
 * @file           : styles_auxiliary_function.c
 * @brief          : Styles auxiliary functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: january, 2026
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "styles_auxiliary_functions.h"





void add_bg_color_to_style(lv_style_t * style, lv_color_t color)
{
	lv_style_set_bg_color(style, color);
	lv_style_set_bg_opa(style, LV_OPA_COVER);
}



void remove_btn_style_properties(lv_style_t * style)
{
	lv_style_set_radius(style, 0);
	lv_style_set_border_width(style, 0);
	lv_style_set_shadow_width(style, 0);
	lv_style_set_outline_width(style, 0);
	lv_style_set_pad_all(style, 0);
}
