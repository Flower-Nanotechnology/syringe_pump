/*
 ******************************************************************************
 * @file           : set_flow_rate_params_screen.c
 * @brief          : Select channel creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2025
 *
 ******************************************************************************
 */


/* Includes ------------------------------------------------------------------*/
#include <microfluidics/set_flow_rate_params_screen.h>


/* Private includes ----------------------------------------------------------*/

// Screens
#include <general/settings_screen.h>                      // back button
#include <general/set_flow_rate_screen.h>                 // channel button
#include <microfluidics/set_flow_rate_ratio_screen.h>     // channel button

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
static lv_obj_t * total_flow_rate_btn,  * total_flow_rate_btn_label,
			    * flow_rate_ratio_btn,  * flow_rate_ratio_btn_label;



/* Private function prototypes -----------------------------------------------*/

static void screen_create(void);

/* BUTTON CALLBACKS ------------------------*/
static void set_tfr_screen_load_cb(lv_event_t * e);
static void set_frr_screen_load_cb(lv_event_t * e);





void set_flow_rate_params_screen_create(void)
{
	screen_create();
}


void set_flow_rate_params_screen_load(int selected_setting_option)
{
	{	// TODO adicionar mutex

		/* Update screen control variables ---------*/
		previous_screen = current_screen;
		current_screen = SCREEN__SELECT_MICROFLUIDICS_PARAM_TO_SET;
	}


	/*  Remove previous callbacks --------------*/
	lv_obj_remove_event_cb(total_flow_rate_btn, set_tfr_screen_load_cb);
	lv_obj_remove_event_cb(flow_rate_ratio_btn, set_frr_screen_load_cb);


	// Add current callback
	lv_obj_add_event_cb(total_flow_rate_btn, set_tfr_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH1);
	lv_obj_add_event_cb(flow_rate_ratio_btn, set_frr_screen_load_cb, LV_EVENT_CLICKED, (void *)CHANNEL__CH2);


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
	title_panel_set_text(&page_header_title, "FLOW RATE");

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);
	title_panel_set_text(&page_header_subtitle, "SELECT A PARAMETER");


	/* =========================================
	 *    BUTTONS
	 * ========================================= */

	/* CHANNEL 1 BUTTON BACKGROUND -----------------------------------------------*/
	total_flow_rate_btn = lv_button_create(screen);
	lv_obj_add_style(total_flow_rate_btn, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(total_flow_rate_btn, 300, 72);
	lv_obj_set_pos(total_flow_rate_btn, 10, 75);


	/* CHANNEL 1 BUTTON LABEL ----------------------------------------------------*/
	total_flow_rate_btn_label = lv_label_create(total_flow_rate_btn);
	lv_obj_remove_style_all(total_flow_rate_btn_label);
	lv_obj_add_style(total_flow_rate_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(total_flow_rate_btn_label, "TOTAL FLOW RATE");
	lv_obj_set_style_text_font(total_flow_rate_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(total_flow_rate_btn_label);


	/* CHANNEL 2 BUTTON BACKGROUND -----------------------------------------------*/
	flow_rate_ratio_btn = lv_button_create(screen);
	lv_obj_add_style(flow_rate_ratio_btn, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(flow_rate_ratio_btn, 300, 72);
	lv_obj_set_pos(flow_rate_ratio_btn, 10, 158);


	/* CHANNEL 2 BUTTON LABEL ----------------------------------------------------*/
	flow_rate_ratio_btn_label = lv_label_create(flow_rate_ratio_btn);
	lv_obj_remove_style_all(flow_rate_ratio_btn_label);
	lv_obj_add_style(flow_rate_ratio_btn_label, &white_text_style, LV_PART_MAIN);
	lv_label_set_text(flow_rate_ratio_btn_label, "FLOW RATE RATIO");
	lv_obj_set_style_text_font(flow_rate_ratio_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(flow_rate_ratio_btn_label);
}


/* EVENT CALLBACK FUNCTIONS ------------------------------------------------------*/


static void set_tfr_screen_load_cb(lv_event_t * e)
{
	set_flow_rate_screen_load(CHANNEL__MICROFLUIDICS);
}

static void set_frr_screen_load_cb(lv_event_t * e)
{
	set_flow_rate_ratio_screen_load(CHANNEL__MICROFLUIDICS);
}
