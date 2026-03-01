/*
 ******************************************************************************
 * @file           : select_channel_screen.c
 * @brief          : Select channel creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2025
 *
 ******************************************************************************
 */


/* Includes ------------------------------------------------------------------*/
#include <general/select_channel_screen.h>


/* Private includes ----------------------------------------------------------*/

// Screens
#include <general/settings_screen.h>                // back button
#include <general/set_target_screen.h>              // channel button
#include <general/set_flow_rate_screen.h>           // channel button
#include <general/set_syringe_diameter_screen.h>    // channel button

// Styles
#include <text_styles.h>
#include <solid_color_bg_styles.h>

// Fonts
#include <fonts_config.h>

// Panels
#include <title_block_structs.h>
#include <title_panel.h>

// Buttons
#include <back_btn.h>

// Type definitions
#include <type_defines.h>



/* Private variables ---------------------------------------------------------*/

/* =========================================
 *    LOGIC
 * ========================================= */

/* OPERATION MODE ---------------------------*/
extern pump_mode_t current_operation_mode;


/* SCREEN ------------------------------------*/
extern screen_t current_screen;
extern screen_t previous_screen;


/* =========================================
 *    USER INTERFACE
 * ========================================= */

static lv_obj_t * screen;

// Titles
static title_panel_t page_header_title;
static title_panel_t page_header_subtitle;

// Back button
static btn_t back_btn;
static back_btn_cb_ctx_t back_btn_cb_ctx = {
	.back_btn_cb_ptr = settings_screen_load,
	.param = SETTING_OPTION__NO_OPTION
};

// Option buttons
static lv_obj_t * ch1_btn,  * ch1_btn_label,
			    * ch2_btn,  * ch2_btn_label;



/* Private function prototypes -----------------------------------------------*/

static void screen_create(void);

/* BUTTON CALLBACKS ------------------------*/
static void set_syringe_diameter_screen_load_cb(lv_event_t * e);
static void set_target_screen_load_cb(lv_event_t * e);
static void set_flow_rate_screen_load_cb(lv_event_t * e);





void select_channel_screen_create(void)
{
	screen_create();
}


void select_channel_screen_load(int selected_setting_option)
{
	/* Update screen control variables ---------*/
	previous_screen = current_screen;


	/*  Remove previous callbacks --------------*/

	// CHANNEL 1
	lv_obj_remove_event_cb(ch1_btn, set_target_screen_load_cb);
	lv_obj_remove_event_cb(ch1_btn, set_flow_rate_screen_load_cb);
	lv_obj_remove_event_cb(ch1_btn, set_syringe_diameter_screen_load_cb);

	// CHANNEL 2
	lv_obj_remove_event_cb(ch2_btn, set_target_screen_load_cb);
	lv_obj_remove_event_cb(ch2_btn, set_flow_rate_screen_load_cb);
	lv_obj_remove_event_cb(ch2_btn, set_syringe_diameter_screen_load_cb);


	switch ((setting_option_t)selected_setting_option)
	{
	case SETTING_OPTION__SET_TARGET:

//		lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), LV_PART_MAIN);

		/* Update screen control variables ---------*/
		current_screen = SCREEN__SELECT_CHANNEL_TARGET;

		title_panel_set_text(&page_header_title, "TARGET");

		// Add current callback
		lv_obj_add_event_cb(ch1_btn, set_target_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH1);
		lv_obj_add_event_cb(ch2_btn, set_target_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH2);

		break;

	case SETTING_OPTION__SET_FLOW_RATE:

		/* Update screen control variables ---------*/
		current_screen = SCREEN__SELECT_CHANNEL_FLOW_RATE;

		title_panel_set_text(&page_header_title, "FLOW RATE");

		// Add current callback
		lv_obj_add_event_cb(ch1_btn, set_flow_rate_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH1);
		lv_obj_add_event_cb(ch2_btn, set_flow_rate_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH2);

		break;

	case SETTING_OPTION__SET_SYRINGE_DIAMETER:

		/* Update screen control variables ---------*/
		current_screen = SCREEN__SELECT_CHANNEL_SYRINGE_DIAMETER;

		title_panel_set_text(&page_header_title, "SYRING DIAMETER");

		// Add current callback
		lv_obj_add_event_cb(ch1_btn, set_syringe_diameter_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH1);
		lv_obj_add_event_cb(ch2_btn, set_syringe_diameter_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH2);

		break;

	case SETTING_OPTION__NO_OPTION:
		break;
	}


	// Load screen
	lv_screen_load(screen);
}





static void screen_create(void)
{
	screen = lv_obj_create(NULL);

	/* =========================================
	 *   PAGE HEADER
	 * ========================================= */

	// Back button
	back_btn_create(screen, &back_btn);
	back_btn_set_cb_ctx(&back_btn, &back_btn_cb_ctx);

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);
	title_panel_set_text(&page_header_subtitle, "SELECT A CHANNEL");


	/* =========================================
	 *    BUTTONS
	 * ========================================= */

	/* CHANNEL 1 BUTTON BACKGROUND -----------------------------------------------*/
	ch1_btn = lv_button_create(screen);
	lv_obj_add_style(ch1_btn, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_btn, 300, 72);
	lv_obj_set_pos(ch1_btn, 10, 75);


	/* CHANNEL 1 BUTTON LABEL ----------------------------------------------------*/
	ch1_btn_label = lv_label_create(ch1_btn);
	lv_obj_remove_style_all(ch1_btn_label);
	lv_obj_add_style(ch1_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(ch1_btn_label, "CHANNEL 1");
	lv_obj_set_style_text_font(ch1_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(ch1_btn_label);


	/* CHANNEL 2 BUTTON BACKGROUND -----------------------------------------------*/
	ch2_btn = lv_button_create(screen);
	lv_obj_add_style(ch2_btn, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_btn, 300, 72);
	lv_obj_set_pos(ch2_btn, 10, 158);


	/* CHANNEL 2 BUTTON LABEL ----------------------------------------------------*/
	ch2_btn_label = lv_label_create(ch2_btn);
	lv_obj_remove_style_all(ch2_btn_label);
	lv_obj_add_style(ch2_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(ch2_btn_label, "CHANNEL 2");
	lv_obj_set_style_text_font(ch2_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(ch2_btn_label);
}


/* EVENT CALLBACK FUNCTIONS ------------------------------------------------------*/

static void set_syringe_diameter_screen_load_cb(lv_event_t * e)
{
	channel_t channel = (channel_t)(uintptr_t)lv_event_get_user_data(e);

	switch(channel)
	{
	case CHANNEL__CH1:
		set_syringe_diameter_screen_load(CHANNEL__CH1);
		break;
	case CHANNEL__CH2:
		set_syringe_diameter_screen_load(CHANNEL__CH2);
		break;
	}
}

static void set_target_screen_load_cb(lv_event_t * e)
{
	channel_t channel = (channel_t)(uintptr_t)lv_event_get_user_data(e);

	switch(channel)
	{
	case CHANNEL__CH1:
		set_target_screen_load(CHANNEL__CH1);
		break;
	case CHANNEL__CH2:
		set_target_screen_load(CHANNEL__CH2);
		break;
	}
}

static void set_flow_rate_screen_load_cb(lv_event_t * e)
{
	channel_t channel = (channel_t)(uintptr_t)lv_event_get_user_data(e);

	switch(channel)
	{
	case CHANNEL__CH1:
		set_flow_rate_screen_load(CHANNEL__CH1);
		break;
	case CHANNEL__CH2:
		set_flow_rate_screen_load(CHANNEL__CH2);
		break;
	}
}
