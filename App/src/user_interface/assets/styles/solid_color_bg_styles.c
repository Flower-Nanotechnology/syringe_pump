/*
 ******************************************************************************
 * @file           : solid_color_bg_styles.c
 * @brief          : Solid color background styles for general objects
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "solid_color_bg_styles.h"

#include "styles_auxiliary_functions.h"
#include "colors.h"


/* Private variables ---------------------------------------------------------*/
lv_style_t black_bg_style;
lv_style_t white_bg_style;
lv_style_t primary_blue_bg_style;
lv_style_t secondary_blue_bg_style;
lv_style_t primary_grey_bg_style;
lv_style_t secondary_grey_bg_style;
lv_style_t red_bg_style;
lv_style_t green_bg_style;

lv_style_t transp_bg_style;


/* Private function prototypes -----------------------------------------------*/
static void black_bg_style_init(void);
static void white_bg_style_init(void);
static void primary_blue_bg_style_init(void);
static void secondary_blue_bg_style_init(void);
static void primary_grey_bg_style_init(void);
static void secondary_grey_bg_style_init(void);
static void red_bg_style_init(void);
static void green_bg_style_init(void);

static void transp_bg_style_init(void);






void solid_color_bg_styles_init(void)
{
	black_bg_style_init();
	white_bg_style_init();
	primary_blue_bg_style_init();
	secondary_blue_bg_style_init();
	primary_grey_bg_style_init();
	secondary_grey_bg_style_init();
	red_bg_style_init();
	green_bg_style_init();

	transp_bg_style_init();
}





// BLACK
static void black_bg_style_init(void)
{
	lv_style_init(&black_bg_style);
	add_bg_color_to_style(&black_bg_style, lv_color_black());
	remove_btn_style_properties(&black_bg_style);
}


// WHITE
static void white_bg_style_init(void)
{
	lv_style_init(&white_bg_style);
	add_bg_color_to_style(&white_bg_style, lv_color_white());
	remove_btn_style_properties(&white_bg_style);
}


// PRIMARY BLUE
static void primary_blue_bg_style_init(void)
{
	lv_style_init(&primary_blue_bg_style);
	add_bg_color_to_style(&primary_blue_bg_style, lv_color_hex(PRIMARY_BLUE));
	remove_btn_style_properties(&primary_blue_bg_style);
}


// SECONDARY BLUE
static void secondary_blue_bg_style_init(void)
{
	lv_style_init(&secondary_blue_bg_style);
	add_bg_color_to_style(&secondary_blue_bg_style, lv_color_hex(SECONDARY_BLUE));
	remove_btn_style_properties(&secondary_blue_bg_style);
}


// PRIMARY GREY
static void primary_grey_bg_style_init(void)
{
	lv_style_init(&primary_grey_bg_style);
	add_bg_color_to_style(&primary_grey_bg_style, lv_color_hex(PRIMARY_GREY));
	remove_btn_style_properties(&primary_grey_bg_style);
}


// SECONDARY GREY
static void secondary_grey_bg_style_init(void)
{
	lv_style_init(&secondary_grey_bg_style);
	add_bg_color_to_style(&secondary_grey_bg_style, lv_color_hex(SECONDARY_GREY));
	remove_btn_style_properties(&secondary_grey_bg_style);
}


// RED
static void red_bg_style_init(void)
{
	lv_style_init(&red_bg_style);
	add_bg_color_to_style(&red_bg_style, lv_color_hex(RED));
	remove_btn_style_properties(&red_bg_style);
}


// GREEN
static void green_bg_style_init(void)
{
	lv_style_init(&green_bg_style);
	add_bg_color_to_style(&green_bg_style, lv_color_hex(GREEN));
	remove_btn_style_properties(&green_bg_style);
}






// TRANSPARENT
static void transp_bg_style_init(void)
{
	lv_style_init(&transp_bg_style);
	lv_style_set_bg_opa(&transp_bg_style, LV_OPA_TRANSP);
	remove_btn_style_properties(&transp_bg_style);
}

