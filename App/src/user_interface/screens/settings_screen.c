/*
 ******************************************************************************
 * @file           : settings_screen.c
 * @brief          : Settings screen creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "settings_screen.h"

// Screens
#include "main_screen.h"
#include "select_channel_screen.h"

// Styles
#include "solid_color_bg_styles.h"
#include "text_styles.h"

// Fonts
#include "fonts_config.h"

// Panels
#include "title_panel.h"
#include "title_block_structs.h"

// Buttons
#include "back_btn.h"

// Type definitions
#include "type_defines.h"


/* Private variables ---------------------------------------------------------*/
static lv_obj_t * screen;

// Titles
static title_panel_t page_header_title;
static title_panel_t page_header_subtitle;

// Back button
static btn_t back_btn;
static back_btn_cb_ctx_t back_btn_cb_ctx = {
	.back_btn_cb_ptr = main_screen_load,
	.param = SETTING_OPTION__NO_OPTION
};

// Option buttons
static lv_obj_t * set_syring_diameter_btn_bg, * set_syring_diameter_btn_label,
			    * set_target_btn_bg,          * set_target_btn_label,
			    * set_flow_rate_btn_bg,       * set_flow_rate_btn_label;


/* Private function prototypes -----------------------------------------------*/
static void set_syring_diameter_event_cb(lv_event_t * e);
static void set_target_event_cb(lv_event_t * e);
static void set_flow_rate_event_cb(lv_event_t * e);





void settings_screen_create(void)
{
	screen = lv_obj_create(NULL);


	/* =========================================
	 *    PAGE HEADER
	 * ========================================= */

	// Back button
	back_btn_create(screen, &back_btn, &back_btn_cb_ctx);

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);
	title_panel_set_text(&page_header_title, "SETTINGS");

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);
	title_panel_set_text(&page_header_subtitle, "SELECT AN OPTION");


	/* =========================================
	 *    BUTTONS
	 * ========================================= */

	/* SYRING DIAMETER SELECTION BACKGROUND -------------------------------------------------*/
	set_syring_diameter_btn_bg = lv_button_create(screen);
	lv_obj_add_event_cb(set_syring_diameter_btn_bg, set_syring_diameter_event_cb, LV_EVENT_CLICKED, NULL); // Add callback
	lv_obj_add_style(set_syring_diameter_btn_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(set_syring_diameter_btn_bg, 300, 45);
	lv_obj_set_pos(set_syring_diameter_btn_bg, 10, 185);


	/* SYRING DIAMETER SELECTION LABEL ------------------------------------------------------*/
	set_syring_diameter_btn_label = lv_label_create(set_syring_diameter_btn_bg);
	lv_obj_remove_style_all(set_syring_diameter_btn_label);
	lv_obj_add_style(set_syring_diameter_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(set_syring_diameter_btn_label, "SYRING DIAMETER");
	lv_obj_set_style_text_font(set_syring_diameter_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(set_syring_diameter_btn_label);


	/* SET TARGET BACKGROUND -----------------------------------------------------*/
	set_target_btn_bg = lv_button_create(screen);
	lv_obj_add_event_cb(set_target_btn_bg, set_target_event_cb, LV_EVENT_CLICKED, NULL); // Add callback
	lv_obj_add_style(set_target_btn_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(set_target_btn_bg, 300, 45);
	lv_obj_set_pos(set_target_btn_bg, 10, 75);


	/* SET TARGET LABEL ----------------------------------------------------------*/
	set_target_btn_label = lv_label_create(set_target_btn_bg);
	lv_obj_remove_style_all(set_target_btn_label);
	lv_obj_add_style(set_target_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(set_target_btn_label, "TARGET");
	lv_obj_set_style_text_font(set_target_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(set_target_btn_label);


	/* FLOW RATE BACKGROUND ------------------------------------------------------*/
	set_flow_rate_btn_bg = lv_button_create(screen);
	lv_obj_add_event_cb(set_flow_rate_btn_bg, set_flow_rate_event_cb, LV_EVENT_CLICKED, NULL); // Add callback
	lv_obj_add_style(set_flow_rate_btn_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(set_flow_rate_btn_bg, 300, 45);
	lv_obj_set_pos(set_flow_rate_btn_bg, 10, 130);


	/* FLOW RATE LABEL -----------------------------------------------------------*/
	set_flow_rate_btn_label = lv_label_create(set_flow_rate_btn_bg);
	lv_obj_remove_style_all(set_flow_rate_btn_label);
	lv_obj_add_style(set_flow_rate_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(set_flow_rate_btn_label, "FLOW RATE");
	lv_obj_set_style_text_font(set_flow_rate_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(set_flow_rate_btn_label);
}


void settings_screen_load(int selected_setting_option)
{
	lv_screen_load(screen);
}





/* EVENT CALLBACK FUNCTIONS ------------------------------------------------------*/

static void set_syring_diameter_event_cb(lv_event_t * e)
{
	select_channel_screen_load(SETTING_OPTION__SET_SYRINGE_DIAMETER);
}

static void set_target_event_cb(lv_event_t * e)
{
	select_channel_screen_load(SETTING_OPTION__SET_TARGET);
}

static void set_flow_rate_event_cb(lv_event_t * e)
{
	select_channel_screen_load(SETTING_OPTION__SET_FLOW_RATE);
}
