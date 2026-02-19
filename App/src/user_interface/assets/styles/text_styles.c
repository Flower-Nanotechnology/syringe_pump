/*
 ******************************************************************************
 * @file           : text_styles.c
 * @brief          : Text styles
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "text_styles.h"

#include "colors.h"


/* Private variables ---------------------------------------------------------*/
lv_style_t black_text_style;
lv_style_t white_text_style;
lv_style_t red_text_style;


/* Private function prototypes -----------------------------------------------*/
static void black_text_style_init(void);
static void white_text_style_init(void);
static void red_text_style_init(void);





void text_styles_init(void)
{
	black_text_style_init();
	white_text_style_init();
	red_text_style_init();
}





// BLACK TEXT
static void black_text_style_init(void)
{
	lv_style_init(&black_text_style);
	lv_style_set_text_color(&black_text_style, lv_color_black());
	lv_style_set_text_opa(&black_text_style, LV_OPA_COVER);
}


// WHITE TEXT
static void white_text_style_init(void)
{
	lv_style_init(&white_text_style);
	lv_style_set_text_color(&white_text_style, lv_color_white());
	lv_style_set_text_opa(&white_text_style, LV_OPA_COVER);
}

// RED TEXT
static void red_text_style_init(void)
{
	lv_style_init(&red_text_style);
	lv_style_set_text_color(&red_text_style, lv_color_hex(RED));
	lv_style_set_text_opa(&red_text_style, LV_OPA_COVER);
}
