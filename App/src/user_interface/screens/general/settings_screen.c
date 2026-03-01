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



/* Includes ------------------------------------------------------------------*/
#include <general/settings_screen.h>


/* Private includes ----------------------------------------------------------*/

// Screens
#include <injection/main_screen_injection_mode.h>            // back button
#include <microfluidics/main_screen_microfluidics_mode.h>    // back button
#include <general/select_channel_screen.h>                   // setting option buttons
#include <general/set_target_screen.h>                       // setting option button
#include <microfluidics/set_flow_rate_params_screen.h>       // setting option button

// Styles
#include <solid_color_bg_styles.h>
#include <text_styles.h>

// Fonts
#include <fonts_config.h>

// Panels
#include <title_panel.h>
#include <title_block_structs.h>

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
static back_btn_cb_ctx_t back_btn_cb_ctx;

// Option buttons
static lv_obj_t * set_syring_diameter_btn_bg, * set_syring_diameter_btn_label,
			    * set_target_btn_bg,          * set_target_btn_label,
			    * set_flow_rate_btn_bg,       * set_flow_rate_btn_label;



/* Private function prototypes -----------------------------------------------*/

static void screen_create(void);

/* BUTTON CALLBACKS ------------------------*/
static void set_syring_diameter_event_cb(lv_event_t * e);
static void set_target_event_cb__injection_mode(lv_event_t * e);
static void set_target_event_cb__microfluidics_mode(lv_event_t * e);
static void set_flow_rate_event_cb__injection_mode(lv_event_t * e);
static void set_flow_rate_event_cb__microfluidics_mode(lv_event_t * e);





/* Exported functions --------------------------------------------------------*/

void settings_screen_create(void)
{
	screen_create();
}


void settings_screen_load(int selected_setting_option)
{
	// Remove previous callbacks
	lv_obj_remove_event_cb(set_target_btn_bg, set_target_event_cb__injection_mode);
	lv_obj_remove_event_cb(set_target_btn_bg, set_target_event_cb__microfluidics_mode);

	pump_mode_t current_operation_mode_;

	{	// TODO adicionar mutex

		current_operation_mode_ = current_operation_mode;
	}

	switch (current_operation_mode_)
	{
	case PUMP_MODE__INJECTION:

		// Set back button callback
		back_btn_cb_ctx.back_btn_cb_ptr = main_screen_load__injection_mode__;

		// Set 'flow rate' button text
		lv_label_set_text(set_flow_rate_btn_label, "FLOW RATE");

		// Set buttons button callback
		lv_obj_add_event_cb(set_target_btn_bg, set_target_event_cb__injection_mode, LV_EVENT_CLICKED, NULL);
		lv_obj_add_event_cb(set_flow_rate_btn_bg, set_flow_rate_event_cb__injection_mode, LV_EVENT_CLICKED, NULL);

		break;


	case PUMP_MODE__MICROFLUIDICS:

		// Set back button callback
		back_btn_cb_ctx.back_btn_cb_ptr = main_screen_load__microfluidics_mode__;

		// Set 'microfluidics parameters' button text
		lv_label_set_text(set_flow_rate_btn_label, "FLOW RATE PARAMS");

		// Set buttons callback
		lv_obj_add_event_cb(set_target_btn_bg, set_target_event_cb__microfluidics_mode, LV_EVENT_CLICKED, NULL);
		lv_obj_add_event_cb(set_flow_rate_btn_bg, set_flow_rate_event_cb__microfluidics_mode, LV_EVENT_CLICKED, NULL);

		break;
	}

	// Set back button callback
	back_btn_cb_ctx.param = SETTING_OPTION__NO_OPTION;
	back_btn_set_cb_ctx(&back_btn, &back_btn_cb_ctx);


	// Load screen
	lv_screen_load(screen);
}





/* Private functions ---------------------------------------------------------*/

static void screen_create(void)
{
	screen = lv_obj_create(NULL);


	/* =========================================
	 *    PAGE HEADER
	 * ========================================= */

	// Back button
	back_btn_create(screen, &back_btn);

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);
	title_panel_set_text(&page_header_title, "SETTINGS");

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);
	title_panel_set_text(&page_header_subtitle, "SELECT AN OPTION");


	/* =========================================
	 *    BUTTONS
	 * ========================================= */

	/* SET TARGET BACKGROUND -----------------------------------------------------*/
	set_target_btn_bg = lv_button_create(screen);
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
	lv_obj_add_style(set_flow_rate_btn_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(set_flow_rate_btn_bg, 300, 45);
	lv_obj_set_pos(set_flow_rate_btn_bg, 10, 130);


	/* FLOW RATE LABEL -----------------------------------------------------------*/
	set_flow_rate_btn_label = lv_label_create(set_flow_rate_btn_bg);
	lv_obj_remove_style_all(set_flow_rate_btn_label);
	lv_obj_add_style(set_flow_rate_btn_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(set_flow_rate_btn_label, &lv_font_montserrat_semibold_24, LV_PART_MAIN);
	lv_obj_center(set_flow_rate_btn_label);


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
};



/* =========================================
 *    EVENT CALLBACK FUNCTIONS
 * ========================================= */


/* SET SYRINGE DIAMETER ---------------------*/

static void set_syring_diameter_event_cb(lv_event_t * e)
{
	select_channel_screen_load(SETTING_OPTION__SET_SYRINGE_DIAMETER);
}


/* SET TARGET -------------------------------*/

static void set_target_event_cb__injection_mode(lv_event_t * e)
{
	select_channel_screen_load(SETTING_OPTION__SET_TARGET);
}


static void set_target_event_cb__microfluidics_mode(lv_event_t * e)
{
	set_target_screen_load(CHANNEL__MICROFLUIDICS);
}


/* SET FLOW RATE ----------------------------*/

static void set_flow_rate_event_cb__injection_mode(lv_event_t * e)
{
	select_channel_screen_load(SETTING_OPTION__SET_FLOW_RATE);
}


/* SET FLOW RATE RATIO ----------------------*/

static void set_flow_rate_event_cb__microfluidics_mode(lv_event_t * e)
{
	set_flow_rate_params_screen_load(SETTING_OPTION__NO_OPTION);
}
