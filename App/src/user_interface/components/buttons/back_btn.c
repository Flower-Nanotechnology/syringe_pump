/*
 ******************************************************************************
 * @file           : back_btn.c
 * @brief          : Back button create function with stylization
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include "back_btn.h"


/* Private includes ----------------------------------------------------------*/

// Styles
#include "text_styles.h"
#include "solid_color_bg_styles.h"

// Parameters
#include "ui_config.h"

// Type definitions
#include "type_defines.h"



/* Private function prototypes -----------------------------------------------*/
static void back_btn_event_cb(lv_event_t * e);



/* Exported functions --------------------------------------------------------*/

void back_btn_create(lv_obj_t * screen, btn_t * back_btn)
{
	/* BACK BUTTON BACKGROUND ------------------------------------------------*/
	back_btn->btn = lv_button_create(screen);
	lv_obj_add_style(back_btn->btn, &red_bg_style, LV_PART_MAIN);
	lv_obj_set_size(back_btn->btn, 49, 45);
	lv_obj_set_pos(back_btn->btn, 10, 10);


	/* BACK BUTTON ICON ------------------------------------------------------*/
	back_btn->icon = lv_label_create(back_btn->btn);
	lv_obj_remove_style_all(back_btn->icon);
	lv_obj_add_style(back_btn->icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(back_btn->icon, &lv_font_montserrat_24, LV_PART_MAIN);
	lv_label_set_text(back_btn->icon, LV_SYMBOL_NEW_LINE);
	lv_obj_center(back_btn->icon);
}



void back_btn_set_cb_ctx(
		btn_t * back_btn, back_btn_cb_ctx_t * back_btn_ctx)
{
	// Remove previous callback
	lv_obj_remove_event_cb(back_btn->btn, back_btn_event_cb);

	// Add current callback
	lv_obj_add_event_cb(back_btn->btn, back_btn_event_cb, LV_EVENT_CLICKED, back_btn_ctx);
}



/* EVENT CALLBACK FUNCTIONS --------------------------------------------------*/

static void back_btn_event_cb(lv_event_t * e)
{
	// Get back button callback context on the heap
	back_btn_cb_ctx_t * ctx = lv_event_get_user_data(e);

    if (ctx == NULL || ctx->back_btn_cb_ptr == NULL)
        return;

    ctx->back_btn_cb_ptr(ctx->param);
}
