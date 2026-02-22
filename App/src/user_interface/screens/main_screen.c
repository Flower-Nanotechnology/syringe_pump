/*
 ******************************************************************************
 * @file           : main_screen.c
 * @brief          : Main screen creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */



/* Private includes ----------------------------------------------------------*/
#include "main_screen.h"

#include <string.h>

// STYLES
#include "styles.h"
#include "solid_color_bg_styles.h"
#include "text_styles.h"
#include "colors.h"

// FONTS
#include "fonts_config.h"

// SYSTEM
#include "type_definitions.h"

// SCREENS
#include "settings_screen.h"


/* Private variables ---------------------------------------------------------*/

// Screen
static lv_obj_t * screen;

/* =========================================
 *    Mode/Rate block
 * ========================================= */

// Mode block
static lv_obj_t * mode_title_bg, * mode_title_label,
				* mode_dropdown;

pump_modes current_mode = PUMP_MODE__INJECTION;


/* =========================================
 *    Status panel block
 * ========================================= */

// CH1
static lv_obj_t * ch1_name_bg,                 * ch1_name_label,
				* ch1_btn,

				* ch1_flow_rate_title_bg,      * ch1_flow_rate_title_label,
				* ch1_flow_rate_value_bg,      * ch1_flow_rate_value_label,
				* ch1_flow_rate_unit_bg,       * ch1_flow_rate_unit_label,

				* ch1_target_title_bg,         * ch1_target_title_label,
				* ch1_target_selected_mode_bg, * ch1_target_selected_mode_label,
				* ch1_target_value_bg,         * ch1_target_value_label,
				* ch1_target_unit_bg,          * ch1_target_unit_label;

// CH2
static lv_obj_t * ch2_name_bg,                 * ch2_name_label,
				* ch2_btn,

				* ch2_flow_rate_title_bg,      * ch2_flow_rate_title_label,
				* ch2_flow_rate_value_bg,      * ch2_flow_rate_value_label,
				* ch2_flow_rate_unit_bg,       * ch2_flow_rate_unit_label,

				* ch2_target_title_bg,         * ch2_target_title_label,
				* ch2_target_selected_mode_bg, * ch2_target_selected_mode_label,
				* ch2_target_value_bg,         * ch2_target_value_label,
				* ch2_target_unit_bg,          * ch2_target_unit_label;

// Microfluidcs
static lv_obj_t * tfr_title_bg, * tfr_title_label,
	   	   	    * tfr_value_bg, * tfr_value_label,
				* tfr_unit_bg,  * tfr_unit_label,

				* frr_title_bg, * frr_title_label,
				* frr_value_bg, * frr_value_label;


/* =========================================
 *    Settings block
 * ========================================= */

// Target block
static lv_obj_t * settings_btn, * settings_btn_icon,

				* ch1_name_bg_settings,   * ch1_name_label_settings, * ch1_name_left_line, * ch1_name_right_line,
				* ch1_run_btn,            * ch1_run_btn_icon,
				* ch1_back_btn,           * ch1_back_btn_icon,
				* ch1_forward_btn,        * ch1_forward_btn_icon,

				* ch2_name_bg_settings,   * ch2_name_label_settings,  * ch2_name_left_line, * ch2_name_right_line,
				* ch2_run_btn,            * ch2_run_btn_icon,
				* ch2_back_btn,           * ch2_back_btn_icon,
				* ch2_forward_btn,        * ch2_forward_btn_icon;



/* Private function prototypes -----------------------------------------------*/
static void mode_block_create(void);
static void status_panel_block_create(void);
static void settings_block_create(void);

// Button callbacks
static void settings_btn_event_cb(lv_event_t * e);
static void ch1_run_btn_event_cb(lv_event_t * e);
static void ch1_back_btn_event_cb(lv_event_t * e);
static void ch1_forward_btn_event_cb(lv_event_t * e);
static void ch2_run_btn_event_cb(lv_event_t * e);
static void ch2_back_btn_event_cb(lv_event_t * e);
static void ch2_forward_btn_event_cb(lv_event_t * e);
static void ch1_btn_event_cb(lv_event_t * e);
static void ch2_btn_event_cb(lv_event_t * e);

// Dropdown callbacks
static void event_handler(lv_event_t * e);

// UI setters
void set_ch1_run_btn_icon(int state);
void set_ch2_run_btn_icon(int state);

static void update_ui_from_mode();





void main_screen_create(void)
{
	screen = lv_obj_create(NULL);

	mode_block_create();            // Mode/Rate block
	status_panel_block_create();    // Main panel block
	settings_block_create();        // Settings block
}


void main_screen_load(int selected_setting_option)
{
	lv_screen_load(screen);
}






/* MODE BLOCK --------------------------------------------------------------------*/

static void mode_block_create(void)
{
	/* MODE TITLE BACKGROUND -----------------------------------------------------*/
	mode_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(mode_title_bg);
	lv_obj_add_style(mode_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(mode_title_bg, 76, 28);
	lv_obj_set_pos(mode_title_bg, 10, 10);


	/* MODE TITLE LABEL ----------------------------------------------------------*/
	mode_title_label = lv_label_create(mode_title_bg);
	lv_obj_remove_style_all(mode_title_label);
	lv_obj_add_style(mode_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(mode_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(mode_title_label, "MODE");
	lv_obj_align(mode_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* MODE DROPDOWN -------------------------------------------------------------*/
	mode_dropdown = lv_dropdown_create(screen);
	lv_obj_set_size(mode_dropdown, 219, 28);
	lv_obj_set_pos(mode_dropdown, 91, 10);
	lv_dropdown_set_options(mode_dropdown, "INJECTION\n" "MICROFLUIDICS");


	// Dropdown closed
	lv_obj_set_style_bg_color(mode_dropdown, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_bg_opa(mode_dropdown, LV_OPA_COVER, LV_PART_MAIN);
	lv_obj_set_style_text_color(mode_dropdown, lv_color_white(), LV_PART_MAIN);
	lv_obj_set_style_text_font(mode_dropdown, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_set_style_border_width(mode_dropdown, 0, LV_PART_MAIN);
	lv_obj_set_style_radius(mode_dropdown, 0, LV_PART_MAIN);
	lv_obj_add_event_cb(mode_dropdown, event_handler, LV_EVENT_ALL, NULL);
}



/* STATUS PANEL BLOCK --------------------------------------------------------------------*/

static void status_panel_block_create(void)
{
	/* =========================================
	 *    MICROFLUIDCS
	 * ========================================= */

	/* TFR TITLE BACKGROUND ------------------------------------------------------*/
	tfr_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(tfr_title_bg);
	lv_obj_add_style(tfr_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(tfr_title_bg, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(tfr_title_bg, 28, 21);
	lv_obj_set_pos(tfr_title_bg, 10, 48);


	/* TFR TITLE LABEL -----------------------------------------------------------*/
	tfr_title_label = lv_label_create(tfr_title_bg);
	lv_obj_remove_style_all(tfr_title_label);
	lv_obj_add_style(tfr_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(tfr_title_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(tfr_title_label, "TFR");
	lv_obj_align(tfr_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TFR VALUE BACKGROUND ------------------------------------------------------*/
	tfr_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(tfr_value_bg);
	lv_obj_add_style(tfr_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(tfr_value_bg, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(tfr_value_bg, 87, 21);
	lv_obj_set_pos(tfr_value_bg, 43, 48);


	/* TFR VALUE LABEL -----------------------------------------------------------*/
	tfr_value_label = lv_label_create(tfr_value_bg);
	lv_obj_remove_style_all(tfr_value_label);
	lv_obj_add_style(tfr_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(tfr_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(tfr_value_label, "0.0");
	lv_obj_align(tfr_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TFR UNIT BACKGROUND -------------------------------------------------------*/
	tfr_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(tfr_unit_bg);
	lv_obj_add_style(tfr_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(tfr_unit_bg, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(tfr_unit_bg, 44, 21);
	lv_obj_set_pos(tfr_unit_bg, 130, 48);


	/* TFR UNIT LABEL ------------------------------------------------------------*/
	tfr_unit_label = lv_label_create(tfr_unit_bg);
	lv_obj_remove_style_all(tfr_unit_label);
	lv_obj_add_style(tfr_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(tfr_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(tfr_unit_label, "mL/min");
	lv_obj_align(tfr_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* FRR TITLE BACKGROUND ------------------------------------------------------*/
	frr_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(frr_title_bg);
	lv_obj_add_style(frr_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(frr_title_bg, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(frr_title_bg, 98, 21);
	lv_obj_set_pos(frr_title_bg, 179, 48);


	/* TFR TITLE LABEL -----------------------------------------------------------*/
	frr_title_label = lv_label_create(frr_title_bg);
	lv_obj_remove_style_all(frr_title_label);
	lv_obj_add_style(frr_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(frr_title_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(frr_title_label, "FRR(CH1:CH2)");
	lv_obj_align(frr_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* FRR VALUE BACKGROUND ------------------------------------------------------*/
	frr_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(frr_value_bg);
	lv_obj_add_style(frr_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(frr_value_bg, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(frr_value_bg, 28, 21);
	lv_obj_set_pos(frr_value_bg, 282, 48);


	/* FRR VALUE LABEL -----------------------------------------------------------*/
	frr_value_label = lv_label_create(frr_value_bg);
	lv_obj_remove_style_all(frr_value_label);
	lv_obj_add_style(frr_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(frr_value_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(frr_value_label, "1:4");
	lv_obj_align(frr_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* =========================================
	 *    CHANNEL 1
	 * ========================================= */

	/* CH1 NAME BACKGROUND -------------------------------------------------------*/
	ch1_name_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_name_bg);
	lv_obj_add_style(ch1_name_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_name_bg, 28, 49);
	lv_obj_set_pos(ch1_name_bg, 10, 48);


	/* CH1 NAME LABEL ------------------------------------------------------------*/
	ch1_name_label = lv_label_create(ch1_name_bg);
	lv_obj_remove_style_all(ch1_name_label);
	lv_obj_add_style(ch1_name_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_name_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(ch1_name_label, "CH1");
	lv_obj_align(ch1_name_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 FLOW RATE TITLE BACKGROUND --------------------------------------------*/
	ch1_flow_rate_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_flow_rate_title_bg);
	lv_obj_add_style(ch1_flow_rate_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_flow_rate_title_bg, 131, 17);
	lv_obj_set_pos(ch1_flow_rate_title_bg, 43, 48);


	/* CH1 FLOW RATE TITLE LABEL -------------------------------------------------*/
	ch1_flow_rate_title_label = lv_label_create(ch1_flow_rate_title_bg);
	lv_obj_remove_style_all(ch1_flow_rate_title_label);
	lv_obj_add_style(ch1_flow_rate_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_flow_rate_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch1_flow_rate_title_label, "FLOW RATE");
	lv_obj_align(ch1_flow_rate_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 FLOW RATE VALUE BACKGROUND --------------------------------------------*/
	ch1_flow_rate_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_flow_rate_value_bg);
	lv_obj_add_style(ch1_flow_rate_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_flow_rate_value_bg, 87, 32);
	lv_obj_set_pos(ch1_flow_rate_value_bg, 43, 65);


	/* CH1 FLOW RATE VALUE LABEL -------------------------------------------------*/
	ch1_flow_rate_value_label = lv_label_create(ch1_flow_rate_value_bg);
	lv_obj_remove_style_all(ch1_flow_rate_value_label);
	lv_obj_add_style(ch1_flow_rate_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_flow_rate_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch1_flow_rate_value_label, "0.0");
	lv_obj_align(ch1_flow_rate_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 FLOW RATE UNIT BACKGROUND ---------------------------------------------*/
	ch1_flow_rate_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_flow_rate_unit_bg);
	lv_obj_add_style(ch1_flow_rate_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_flow_rate_unit_bg, 44, 32);
	lv_obj_set_pos(ch1_flow_rate_unit_bg, 130, 65);


	/* CH1 FLOW RATE UNIT LABEL --------------------------------------------------*/
	ch1_flow_rate_unit_label = lv_label_create(ch1_flow_rate_unit_bg);
	lv_obj_remove_style_all(ch1_flow_rate_unit_label);
	lv_obj_add_style(ch1_flow_rate_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_flow_rate_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch1_flow_rate_unit_label, "mL/min");
	lv_obj_align(ch1_flow_rate_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 TARGET TITLE BACKGROUND -----------------------------------------------*/
	ch1_target_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_target_title_bg);
	lv_obj_add_style(ch1_target_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_target_title_bg, 77, 17);
	lv_obj_set_pos(ch1_target_title_bg, 179, 48);


	/* CH1 TARGET TITLE LABEL ----------------------------------------------------*/
	ch1_target_title_label = lv_label_create(ch1_target_title_bg);
	lv_obj_remove_style_all(ch1_target_title_label);
	lv_obj_add_style(ch1_target_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_target_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch1_target_title_label, "TARGET:");
	lv_obj_align(ch1_target_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 TARGET SELECTED MODE BACKGROUND ---------------------------------------*/
	ch1_target_selected_mode_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_target_selected_mode_bg);
	lv_obj_add_style(ch1_target_selected_mode_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_target_selected_mode_bg, 54, 17);
	lv_obj_set_pos(ch1_target_selected_mode_bg, 256, 48);


	/* CH1 TARGET SELECTED MODE LABEL --------------------------------------------*/
	ch1_target_selected_mode_label = lv_label_create(ch1_target_selected_mode_bg);
	lv_obj_remove_style_all(ch1_target_selected_mode_label);
	lv_obj_add_style(ch1_target_selected_mode_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_target_selected_mode_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch1_target_selected_mode_label, "Time");
	lv_obj_align(ch1_target_selected_mode_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 TARGET VALUE BACKGROUND -----------------------------------------------*/
	ch1_target_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_target_value_bg);
	lv_obj_add_style(ch1_target_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_target_value_bg, 87, 32);
	lv_obj_set_pos(ch1_target_value_bg, 179, 65);


	/* CH1 TARGET VALUE LABEL ----------------------------------------------------*/
	ch1_target_value_label = lv_label_create(ch1_target_value_bg);
	lv_obj_remove_style_all(ch1_target_value_label);
	lv_obj_add_style(ch1_target_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_target_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch1_target_value_label, "0.0");
	lv_obj_align(ch1_target_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 TARGET UNIT BACKGROUND ------------------------------------------------*/
	ch1_target_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_target_unit_bg);
	lv_obj_add_style(ch1_target_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_target_unit_bg, 44, 32);
	lv_obj_set_pos(ch1_target_unit_bg, 266, 65);


	/* CH1 TARGET UNIT LABEL -----------------------------------------------------*/
	ch1_target_unit_label = lv_label_create(ch1_target_unit_bg);
	lv_obj_remove_style_all(ch1_target_unit_label);
	lv_obj_add_style(ch1_target_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_target_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch1_target_unit_label, "min");
	lv_obj_align(ch1_target_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 BTN BACKGROUND --------------------------------------------------------*/
	ch1_btn = lv_button_create(screen);
	lv_obj_remove_style_all(ch1_btn);
	lv_obj_set_style_bg_opa(ch1_btn, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(ch1_btn, 300, 49);
	lv_obj_set_pos(ch1_btn, 10, 48);
	lv_obj_add_event_cb(ch1_btn, ch1_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* =========================================
	 *    CHANNEL 2
	 * ========================================= */

	/* CH2 NAME BACKGROUND -------------------------------------------------------*/
	ch2_name_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_name_bg);
	lv_obj_add_style(ch2_name_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_name_bg, 28, 49);
	lv_obj_set_pos(ch2_name_bg, 10, 107);


	/* CH2 NAME LABEL ------------------------------------------------------------*/
	ch2_name_label = lv_label_create(ch2_name_bg);
	lv_obj_remove_style_all(ch2_name_label);
	lv_obj_add_style(ch2_name_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_name_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(ch2_name_label, "CH2");
	lv_obj_align(ch2_name_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 FLOW RATE TITLE BACKGROUND --------------------------------------------*/
	ch2_flow_rate_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_flow_rate_title_bg);
	lv_obj_add_style(ch2_flow_rate_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_flow_rate_title_bg, 131, 17);
	lv_obj_set_pos(ch2_flow_rate_title_bg, 43, 107);


	/* CH2 FLOW RATE TITLE LABEL -------------------------------------------------*/
	ch2_flow_rate_title_label = lv_label_create(ch2_flow_rate_title_bg);
	lv_obj_remove_style_all(ch2_flow_rate_title_label);
	lv_obj_add_style(ch2_flow_rate_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_flow_rate_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch2_flow_rate_title_label, "FLOW RATE");
	lv_obj_align(ch2_flow_rate_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 FLOW RATE VALUE BACKGROUND --------------------------------------------*/
	ch2_flow_rate_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_flow_rate_value_bg);
	lv_obj_add_style(ch2_flow_rate_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_flow_rate_value_bg, 87, 32);
	lv_obj_set_pos(ch2_flow_rate_value_bg, 43, 124);


	/* CH2 FLOW RATE VALUE LABEL -------------------------------------------------*/
	ch2_flow_rate_value_label = lv_label_create(ch2_flow_rate_value_bg);
	lv_obj_remove_style_all(ch2_flow_rate_value_label);
	lv_obj_add_style(ch2_flow_rate_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_flow_rate_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch2_flow_rate_value_label, "0.0");
	lv_obj_align(ch2_flow_rate_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 FLOW RATE UNIT BACKGROUND ---------------------------------------------*/
	ch2_flow_rate_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_flow_rate_unit_bg);
	lv_obj_add_style(ch2_flow_rate_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_flow_rate_unit_bg, 44, 32);
	lv_obj_set_pos(ch2_flow_rate_unit_bg, 130, 124);


	/* CH2 FLOW RATE UNIT LABEL --------------------------------------------------*/
	ch2_flow_rate_unit_label = lv_label_create(ch2_flow_rate_unit_bg);
	lv_obj_remove_style_all(ch2_flow_rate_unit_label);
	lv_obj_add_style(ch2_flow_rate_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_flow_rate_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch2_flow_rate_unit_label, "mL/min");
	lv_obj_align(ch2_flow_rate_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 TARGET TITLE BACKGROUND -----------------------------------------------*/
	ch2_target_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_target_title_bg);
	lv_obj_add_style(ch2_target_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_target_title_bg, 77, 17);
	lv_obj_set_pos(ch2_target_title_bg, 179, 107);


	/* CH2 TARGET TITLE LABEL ----------------------------------------------------*/
	ch2_target_title_label = lv_label_create(ch2_target_title_bg);
	lv_obj_remove_style_all(ch2_target_title_label);
	lv_obj_add_style(ch2_target_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_target_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch2_target_title_label, "TARGET:");
	lv_obj_align(ch2_target_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 TARGET SELECTED MODE BACKGROUND ---------------------------------------*/
	ch2_target_selected_mode_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_target_selected_mode_bg);
	lv_obj_add_style(ch2_target_selected_mode_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_target_selected_mode_bg, 54, 17);
	lv_obj_set_pos(ch2_target_selected_mode_bg, 256, 107);


	/* CH2 TARGET SELECTED MODE LABEL --------------------------------------------*/
	ch2_target_selected_mode_label = lv_label_create(ch2_target_selected_mode_bg);
	lv_obj_remove_style_all(ch2_target_selected_mode_label);
	lv_obj_add_style(ch2_target_selected_mode_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_target_selected_mode_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch2_target_selected_mode_label, "Volume");
	lv_obj_align(ch2_target_selected_mode_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 TARGET VALUE BACKGROUND -----------------------------------------------*/
	ch2_target_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_target_value_bg);
	lv_obj_add_style(ch2_target_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_target_value_bg, 87, 32);
	lv_obj_set_pos(ch2_target_value_bg, 179, 124);


	/* CH2 TARGET VALUE LABEL ----------------------------------------------------*/
	ch2_target_value_label = lv_label_create(ch2_target_value_bg);
	lv_obj_remove_style_all(ch2_target_value_label);
	lv_obj_add_style(ch2_target_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_target_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch2_target_value_label, "0.0");
	lv_obj_align(ch2_target_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 TARGET UNIT BACKGROUND ------------------------------------------------*/
	ch2_target_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_target_unit_bg);
	lv_obj_add_style(ch2_target_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_target_unit_bg, 44, 32);
	lv_obj_set_pos(ch2_target_unit_bg, 266, 124);


	/* CH2 TARGET UNIT LABEL -----------------------------------------------------*/
	ch2_target_unit_label = lv_label_create(ch2_target_unit_bg);
	lv_obj_remove_style_all(ch2_target_unit_label);
	lv_obj_add_style(ch2_target_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_target_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch2_target_unit_label, "mL");
	lv_obj_align(ch2_target_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 BTN BACKGROUND --------------------------------------------------------*/
	ch2_btn = lv_button_create(screen);
	lv_obj_remove_style_all(ch2_btn);
	lv_obj_set_style_bg_opa(ch2_btn, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(ch2_btn, 300, 49);
	lv_obj_set_pos(ch2_btn, 10, 107);
	lv_obj_add_event_cb(ch2_btn, ch2_btn_event_cb, LV_EVENT_CLICKED, NULL);
}



/* SETTINGS BLOCK ----------------------------------------------------------------*/

static void settings_block_create(void)
{
	/* =========================================
	 *    Settings button
	 * ========================================= */

	/* SETTINGS BUTTON BACKGROUND ------------------------------------------------*/
	settings_btn = lv_button_create(screen);
	lv_obj_add_style(settings_btn, &secondary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(settings_btn, 60, 64);
	lv_obj_set_pos(settings_btn, 130, 166);
	lv_obj_add_event_cb(settings_btn, settings_btn_event_cb, LV_EVENT_CLICKED, NULL);

	/* SETTING BUTTON ICON BACKGROUND --------------------------------------------*/
    settings_btn_icon = lv_label_create(settings_btn);
    lv_obj_remove_style_all(settings_btn_icon);
    lv_obj_add_style(settings_btn_icon, &white_text_style, LV_PART_MAIN);
    lv_obj_set_style_text_font(settings_btn_icon, &lv_font_montserrat_32, LV_PART_MAIN);
	lv_label_set_text(settings_btn_icon, LV_SYMBOL_SETTINGS);
    lv_obj_center(settings_btn_icon);


	/* =========================================
	 *    CH1 buttons
	 * ========================================= */

    /* CHANNEL 1 NAME BACKGROUND -------------------------------------------------*/
    ch1_name_bg_settings = lv_obj_create(screen);
    lv_obj_remove_style_all(ch1_name_bg_settings);
	lv_obj_set_size(ch1_name_bg_settings, 29, 16);
	lv_obj_set_pos(ch1_name_bg_settings, 53, 159);


	/* CHANNEL 1 NAME LABEL ------------------------------------------------------*/
	ch1_name_label_settings = lv_label_create(ch1_name_bg_settings);
	lv_obj_remove_style_all(ch1_name_label_settings);
	lv_obj_add_style(ch1_name_label_settings, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_name_label_settings, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(ch1_name_label_settings, "CH1");
	lv_obj_align(ch1_name_label_settings, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CHANNEL 1 NAME LEFT LINE --------------------------------------------------*/
	ch1_name_left_line = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_name_left_line);
	lv_obj_add_style(ch1_name_left_line, &black_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_name_left_line, 43, 3);
	lv_obj_set_pos(ch1_name_left_line, 10, 166);


	/* CHANNEL 1 NAME RIGHT LINE -------------------------------------------------*/
	ch1_name_right_line = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_name_right_line);
	lv_obj_add_style(ch1_name_right_line, &black_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_name_right_line, 43, 3);
	lv_obj_set_pos(ch1_name_right_line, 82, 166);


	/* CHANNEL 1 BACK BUTTON BACKGROUND ------------------------------------------*/
	ch1_back_btn = lv_button_create(screen);
	lv_obj_add_style(ch1_back_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_back_btn, 35, 52);
	lv_obj_set_pos(ch1_back_btn, 10, 178);
	lv_obj_add_event_cb(ch1_back_btn, ch1_back_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* CHANNEL 1 BACK BUTTON ICON ------------------------------------------------*/
	ch1_back_btn_icon = lv_label_create(ch1_back_btn);
	lv_obj_add_style(ch1_back_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_back_btn_icon, &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(ch1_back_btn_icon, LV_SYMBOL_PREV);
	lv_obj_center(ch1_back_btn_icon);


	/* CHANNEL 1 RUN BUTTON BACKGROUND -------------------------------------------*/
	ch1_run_btn = lv_button_create(screen);
	lv_obj_add_style(ch1_run_btn, &red_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_run_btn, 35, 52);
	lv_obj_set_pos(ch1_run_btn, 50, 178);
	lv_obj_add_event_cb(ch1_run_btn, ch1_run_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* CHANNEL 1 RUN BUTTON ICON -------------------------------------------------*/
	ch1_run_btn_icon = lv_label_create(ch1_run_btn);
    lv_obj_add_style(ch1_run_btn_icon, &white_text_style, LV_PART_MAIN);
    lv_obj_set_style_text_font(ch1_run_btn_icon, &lv_font_montserrat_22, LV_PART_MAIN);
    lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);
    lv_obj_center(ch1_run_btn_icon);


	/* CHANNEL 1 FORWARD BUTTON BACKGROUND ---------------------------------------*/
	ch1_forward_btn = lv_button_create(screen);
	lv_obj_add_style(ch1_forward_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_forward_btn, 35, 52);
	lv_obj_set_pos(ch1_forward_btn, 90, 178);
	lv_obj_add_event_cb(ch1_forward_btn, ch1_forward_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* CHANNEL 1 FORWARD BUTTON ICON ---------------------------------------------*/
	ch1_forward_btn_icon = lv_label_create(ch1_forward_btn);
	lv_obj_add_style(ch1_forward_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_forward_btn_icon, &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(ch1_forward_btn_icon, LV_SYMBOL_NEXT);
	lv_obj_center(ch1_forward_btn_icon);



	/* =========================================
	 *    CH2 buttons
	 * ========================================= */

	/* CHANNEL 2 NAME BACKGROUND -------------------------------------------------*/
	ch2_name_bg_settings = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_name_bg_settings);
	lv_obj_set_size(ch2_name_bg_settings, 29, 16);
	lv_obj_set_pos(ch2_name_bg_settings, 238, 159);


	/* CHANNEL 2 NAME LABEL ------------------------------------------------------*/
	ch2_name_label_settings = lv_label_create(ch2_name_bg_settings);
	lv_obj_remove_style_all(ch2_name_label_settings);
	lv_obj_add_style(ch2_name_label_settings, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_name_label_settings,  &lv_font_montserrat_12, LV_PART_MAIN);
	lv_label_set_text(ch2_name_label_settings, "CH2");
	lv_obj_align(ch2_name_label_settings, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CHANNEL 2 NAME LEFT LINE --------------------------------------------------*/
	ch2_name_left_line = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_name_left_line);
	lv_obj_add_style(ch2_name_left_line, &black_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_name_left_line, 43, 3);
	lv_obj_set_pos(ch2_name_left_line, 195, 166);


	/* CHANNEL 2 NAME RIGHT LINE -------------------------------------------------*/
	ch2_name_right_line = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_name_right_line);
	lv_obj_add_style(ch2_name_right_line, &black_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_name_right_line, 43, 3);
	lv_obj_set_pos(ch2_name_right_line, 267, 166);


	/* CHANNEL 2 BACK BUTTON BACKGROUND ------------------------------------------*/
	ch2_back_btn = lv_button_create(screen);
	lv_obj_add_style(ch2_back_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_back_btn, 35, 52);
	lv_obj_set_pos(ch2_back_btn, 195, 178);
	lv_obj_add_event_cb(ch2_back_btn, ch2_back_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* CHANNEL 2 BACK BUTTON ICON ------------------------------------------------*/
	ch2_back_btn_icon = lv_label_create(ch2_back_btn);
	lv_obj_add_style(ch2_back_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_back_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(ch2_back_btn_icon, LV_SYMBOL_PREV);
	lv_obj_center(ch2_back_btn_icon);


	/* CHANNEL 2 RUN BUTTON BACKGROUND -------------------------------------------*/
	ch2_run_btn = lv_button_create(screen);
	lv_obj_add_style(ch2_run_btn, &red_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_run_btn, 35, 52);
	lv_obj_set_pos(ch2_run_btn, 235, 178);
	lv_obj_add_event_cb(ch2_run_btn, ch2_run_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* CHANNEL 2 RUN BUTTON ICON -------------------------------------------------*/
	ch2_run_btn_icon = lv_label_create(ch2_run_btn);
	lv_obj_add_style(ch2_run_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_run_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);
	lv_obj_center(ch2_run_btn_icon);


	/* CHANNEL 2 FORWARD BUTTON BACKGROUND ---------------------------------------*/
	ch2_forward_btn = lv_button_create(screen);
	lv_obj_add_style(ch2_forward_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_forward_btn, 35, 52);
	lv_obj_set_pos(ch2_forward_btn, 275, 178);
	lv_obj_add_event_cb(ch2_forward_btn, ch2_forward_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* CHANNEL 2 FORWARD BUTTON ICON ---------------------------------------------*/
	ch2_forward_btn_icon = lv_label_create(ch2_forward_btn);
	lv_obj_add_style(ch2_forward_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_run_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(ch2_forward_btn_icon, LV_SYMBOL_NEXT);
	lv_obj_center(ch2_forward_btn_icon);
}



/* =========================================
 *    EVENT CALLBACK FUNCTIONS
 * ========================================= */


/* BUTTONS -----------------------------------------------------------------------*/

static void settings_btn_event_cb(lv_event_t * e)
{
	settings_screen_load(SETTING_OPTION__NO_OPTION);
}

static void ch1_run_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
}

static void ch1_back_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_PINK), LV_PART_MAIN);
}

static void ch1_forward_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_ORANGE), LV_PART_MAIN);
}

static void ch2_run_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_PURPLE), LV_PART_MAIN);
}

static void ch2_back_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_BROWN), LV_PART_MAIN);
}

static void ch2_forward_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
}

static void ch1_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
}

static void ch2_btn_event_cb(lv_event_t * e)
{
	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_PINK), LV_PART_MAIN);
}



/* DROPDOWN ----------------------------------------------------------------------*/

static void event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target_obj(e);

    if(code == LV_EVENT_READY)   // dropdown opened
	{
		lv_obj_t * list = lv_dropdown_get_list(mode_dropdown);

		if(list)
		{
			// Whole opened widget
			lv_obj_set_style_bg_color(list, lv_color_hex(SECONDARY_BLUE), LV_PART_MAIN);
			lv_obj_set_style_text_color(list, lv_color_white(), LV_PART_MAIN);
			lv_obj_set_style_text_font(list, &lv_font_montserrat_semibold_14, LV_PART_MAIN);
			lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
			lv_obj_set_style_radius(list, 0, LV_PART_MAIN);

			// Selected option
			lv_obj_set_style_bg_color(list, lv_color_hex(PRIMARY_GREY), LV_PART_SELECTED | LV_STATE_CHECKED);
			lv_obj_set_style_text_color(list, lv_color_black(), LV_PART_SELECTED | LV_STATE_CHECKED);
			lv_obj_set_style_text_font(list, &lv_font_montserrat_semibold_14, LV_PART_SELECTED | LV_STATE_CHECKED);
			lv_obj_set_style_border_width(list, 0, LV_PART_SELECTED | LV_STATE_CHECKED);
			lv_obj_set_style_radius(list, 0, LV_PART_SELECTED | LV_STATE_CHECKED);
		}
	}

    if(code == LV_EVENT_VALUE_CHANGED)
    {
        uint16_t sel = lv_dropdown_get_selected(obj);

        if (sel == 0)      // INJECTION
        	current_mode = PUMP_MODE__INJECTION;
        else if (sel == 1) // MICROFLUIDICS
        	current_mode = PUMP_MODE__MICROFLUIDICS;

        update_ui_from_mode();
    }
}



/* =========================================
 *    UI SETTERS
 * ========================================= */


/* CH1 RUN BTN ICON --------------------------------------------------------------*/

void set_ch1_run_btn_icon(int state)
{
	if(ch1_run_btn == NULL || ch1_run_btn_icon == NULL)
		return;

	switch(state)
	{
		case CHANNEL_STATE__RUNNING:
			lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PAUSE);
			break;

		case CHANNEL_STATE__STOPPED:
			default:
				lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);

	}
}


/* CH2 RUN BTN ICON --------------------------------------------------------------*/

void set_ch2_run_btn_icon(int state)
{
	if(ch2_run_btn == NULL || ch2_run_btn_icon == NULL)
		return;

	switch(state)
	{
		case CHANNEL_STATE__RUNNING:
			lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PAUSE);
			break;

		case CHANNEL_STATE__STOPPED:
			default:
				lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);

	}
}


/* UPDATE UI FROM MODE -----------------------------------------------------------*/

static void update_ui_from_mode()
{
	if (current_mode == PUMP_MODE__INJECTION)
	{
		/* =========================================
		 *    CHANNEL 1
		 * ========================================= */

		/* CH1 NAME BACKGROUND -------------------------------------------------------*/
		lv_obj_set_size(ch1_name_bg, 28, 49);
		lv_obj_set_pos(ch1_name_bg, 10, 48);

		/* CH1 FLOW RATE TITLE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch1_flow_rate_title_bg, 131, 17);
		lv_obj_set_pos(ch1_flow_rate_title_bg, 43, 48);

		/* CH1 FLOW RATE VALUE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch1_flow_rate_value_bg, 87, 32);
		lv_obj_set_pos(ch1_flow_rate_value_bg, 43, 65);

		/* CH1 FLOW RATE UNIT BACKGROUND ---------------------------------------------*/
		lv_obj_set_size(ch1_flow_rate_unit_bg, 44, 32);
		lv_obj_set_pos(ch1_flow_rate_unit_bg, 130, 65);

		/* CH1 TARGET TITLE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch1_target_title_bg, 77, 17);
		lv_obj_set_pos(ch1_target_title_bg, 179, 48);

		/* CH1 TARGET SELECTED MODE BACKGROUND ---------------------------------------*/
		lv_obj_set_size(ch1_target_selected_mode_bg, 54, 17);
		lv_obj_set_pos(ch1_target_selected_mode_bg, 256, 48);

		/* CH1 TARGET VALUE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch1_target_value_bg, 87, 32);
		lv_obj_set_pos(ch1_target_value_bg, 179, 65);

		/* CH1 TARGET UNIT BACKGROUND ------------------------------------------------*/
		lv_obj_set_size(ch1_target_unit_bg, 44, 32);
		lv_obj_set_pos(ch1_target_unit_bg, 266, 65);

		/* CH1 BTN BACKGROUND --------------------------------------------------------*/
		lv_obj_set_size(ch1_btn, 300, 49);
		lv_obj_set_pos(ch1_btn, 10, 48);


		/* =========================================
		 *    CHANNEL 2
		 * ========================================= */

		/* CH2 NAME BACKGROUND -------------------------------------------------------*/
		lv_obj_set_size(ch2_name_bg, 28, 49);
		lv_obj_set_pos(ch2_name_bg, 10, 107);

		/* CH2 FLOW RATE TITLE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch2_flow_rate_title_bg, 131, 17);
		lv_obj_set_pos(ch2_flow_rate_title_bg, 43, 107);

		/* CH2 FLOW RATE VALUE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch2_flow_rate_value_bg, 87, 32);
		lv_obj_set_pos(ch2_flow_rate_value_bg, 43, 124);

		/* CH2 FLOW RATE UNIT BACKGROUND ---------------------------------------------*/
		lv_obj_set_size(ch2_flow_rate_unit_bg, 44, 32);
		lv_obj_set_pos(ch2_flow_rate_unit_bg, 130, 124);

		/* CH2 TARGET TITLE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch2_target_title_bg, 77, 17);
		lv_obj_set_pos(ch2_target_title_bg, 179, 107);

		/* CH2 TARGET SELECTED MODE BACKGROUND ---------------------------------------*/
		lv_obj_set_size(ch2_target_selected_mode_bg, 54, 17);
		lv_obj_set_pos(ch2_target_selected_mode_bg, 256, 107);

		/* CH2 TARGET VALUE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch2_target_value_bg, 87, 32);
		lv_obj_set_pos(ch2_target_value_bg, 179, 124);

		/* CH2 TARGET UNIT BACKGROUND ------------------------------------------------*/
		lv_obj_set_size(ch2_target_unit_bg, 44, 32);
		lv_obj_set_pos(ch2_target_unit_bg, 266, 124);

		/* CH2 BTN BACKGROUND --------------------------------------------------------*/
		lv_obj_set_size(ch2_btn, 300, 49);
		lv_obj_set_pos(ch2_btn, 10, 107);
	} else
	if (current_mode == PUMP_MODE__MICROFLUIDICS)
	{
		/* =========================================
		 *    MICROFLUIDICS
		 * ========================================= */

		/* TFR TITLE BACKGROUND ------------------------------------------------------*/
		lv_obj_set_style_bg_opa(tfr_title_bg, LV_OPA_COVER, LV_PART_MAIN);

		/* TFR VALUE BACKGROUND ------------------------------------------------------*/
		lv_obj_set_style_bg_opa(tfr_value_bg, LV_OPA_COVER, LV_PART_MAIN);

		/* TFR UNIT BACKGROUND -------------------------------------------------------*/
		lv_obj_set_style_bg_opa(tfr_unit_bg,  LV_OPA_COVER, LV_PART_MAIN);

		/* FRR TITLE BACKGROUND ------------------------------------------------------*/
		lv_obj_set_style_bg_opa(frr_title_bg, LV_OPA_COVER, LV_PART_MAIN);

		/* FRR VALUE BACKGROUND ------------------------------------------------------*/
		lv_obj_set_style_bg_opa(frr_value_bg, LV_OPA_COVER, LV_PART_MAIN);



		/* =========================================
		 *    CHANNEL 1
		 * ========================================= */

		/* CH1 BTN BACKGROUND --------------------------------------------------------*/
		lv_obj_set_size(ch1_btn, 300, 36);
		lv_obj_set_pos(ch1_btn, 10, 79);

		/* CH1 NAME BACKGROUND -------------------------------------------------------*/
		lv_obj_set_size(ch1_name_bg, 28, 36);
		lv_obj_set_pos(ch1_name_bg, 10, 79);

		/* CH1 FLOW RATE TITLE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch1_flow_rate_title_bg, 131, 15);
		lv_obj_set_pos(ch1_flow_rate_title_bg, 43, 79);

		/* CH1 FLOW RATE VALUE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch1_flow_rate_value_bg, 87, 21);
		lv_obj_set_pos(ch1_flow_rate_value_bg, 43, 94);

		/* CH1 FLOW RATE UNIT BACKGROUND ---------------------------------------------*/
		lv_obj_set_size(ch1_flow_rate_unit_bg, 44, 21);
		lv_obj_set_pos(ch1_flow_rate_unit_bg, 130, 94);

		/* CH1 TARGET TITLE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch1_target_title_bg, 77, 15);
		lv_obj_set_pos(ch1_target_title_bg, 179, 79);

		/* CH1 TARGET SELECTED MODE BACKGROUND ---------------------------------------*/
		lv_obj_set_size(ch1_target_selected_mode_bg, 54, 17);
		lv_obj_set_pos(ch1_target_selected_mode_bg, 256, 79);

		/* CH1 TARGET VALUE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch1_target_value_bg, 87, 21);
		lv_obj_set_pos(ch1_target_value_bg, 179, 94);

		/* CH1 TARGET UNIT BACKGROUND ------------------------------------------------*/
		lv_obj_set_size(ch1_target_unit_bg, 44, 21);
		lv_obj_set_pos(ch1_target_unit_bg, 266, 94);


		/* =========================================
		 *    CHANNEL 2
		 * ========================================= */

		/* CH2 BTN BACKGROUND --------------------------------------------------------*/
		lv_obj_set_size(ch2_btn, 300, 36);
		lv_obj_set_pos(ch2_btn, 10, 123);

		/* CH2 NAME BACKGROUND -------------------------------------------------------*/
		lv_obj_set_size(ch2_name_bg, 28, 36);
		lv_obj_set_pos(ch2_name_bg, 10, 123);

		/* CH2 FLOW RATE TITLE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch2_flow_rate_title_bg, 131, 15);
		lv_obj_set_pos(ch2_flow_rate_title_bg, 43, 123);

		/* CH2 FLOW RATE VALUE BACKGROUND --------------------------------------------*/
		lv_obj_set_size(ch2_flow_rate_value_bg, 87, 21);
		lv_obj_set_pos(ch2_flow_rate_value_bg, 43, 138);

		/* CH2 FLOW RATE UNIT BACKGROUND ---------------------------------------------*/
		lv_obj_set_size(ch2_flow_rate_unit_bg, 44, 21);
		lv_obj_set_pos(ch2_flow_rate_unit_bg, 130, 138);

		/* CH2 TARGET TITLE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch2_target_title_bg, 77, 17);
		lv_obj_set_pos(ch2_target_title_bg, 179, 123);

		/* CH2 TARGET SELECTED MODE BACKGROUND ---------------------------------------*/
		lv_obj_set_size(ch2_target_selected_mode_bg, 54, 15);
		lv_obj_set_pos(ch2_target_selected_mode_bg, 256, 123);

		/* CH2 TARGET VALUE BACKGROUND -----------------------------------------------*/
		lv_obj_set_size(ch2_target_value_bg, 87, 21);
		lv_obj_set_pos(ch2_target_value_bg, 179, 138);

		/* CH2 TARGET UNIT BACKGROUND ------------------------------------------------*/
		lv_obj_set_size(ch2_target_unit_bg, 44, 21);
		lv_obj_set_pos(ch2_target_unit_bg, 266, 138);
	}
}
