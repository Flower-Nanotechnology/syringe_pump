/*
 ******************************************************************************
 * @file           : main_screen_microfluidics_mode.c
 * @brief          : Main screen creation, stylization and load functions.
 * 					 MODE: Microfluidics
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2026
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <microfluidics/main_screen_microfluidics_mode.h>


/* Private includes ----------------------------------------------------------*/

#include <cmsis_os.h>

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Screen
#include <general/settings_screen.h>                        // settings button
#include <injection/main_screen_injection_mode.h>           // Mode drop-down

// Styles
#include <solid_color_bg_styles.h>
#include <text_styles.h>
#include <colors.h>

// Font
#include <fonts_config.h>

// System
#include <type_defines.h>

// Auxiliary functions
#include <auxiliary_functions.h>



/* Private variables ---------------------------------------------------------*/

/* =========================================
 *    LOGIC
 * ========================================= */

/* RTOS -------------------------------------*/
extern osMutexId_t channels_info_mutex_handle;
extern osMutexId_t lvgl_mutex_handle;
extern osThreadId_t motor_control_task_handle;


/* OPERATION MODE ---------------------------*/
extern pump_mode_t current_operation_mode;


/* MOTOR PARAMS -----------------------------*/
extern motor_params_t uf_params;

/* MOTOR STATUS -----------------------------*/
extern channel_state_t channel_state_ch1;
extern channel_state_t channel_state_ch2;
extern channel_state_t channel_state_uf;


/* TARGET -----------------------------------*/

// CHANNEL 1
extern target_t current_target_type_ch1;
extern double   current_target_value_ch1;
extern unit_t   current_target_unit_ch1;

// CHANNEL 2
extern target_t current_target_type_ch2;
extern double   current_target_value_ch2;
extern unit_t   current_target_unit_ch2;

// MICROFLUIDICS
extern target_t current_target_type_uf;
extern double   current_target_value_uf;
extern unit_t   current_target_unit_uf;


/* FLOW RATE --------------------------------*/

// CHANNEL 1
extern double current_flow_rate_ch1;
extern unit_t current_flow_unit_ch1;

// CHANNEL 2
extern double current_flow_rate_ch2;
extern unit_t current_flow_unit_ch2;

// MICROFLUIDICS
extern double current_tfr;
extern unit_t current_tfr_unit;

extern frr_t  current_frr;


/* SYRING DIAMETER --------------------------*/
extern double current_syringe_diameter_ch1;
extern double current_syringe_diameter_ch2;


/* SCREEN ------------------------------------*/
extern screen_t current_screen;
extern screen_t previous_screen;



/* =========================================
 *    USER INTERFACE
 * ========================================= */

// Screen
static lv_obj_t * screen;


/* MODE BLOCK -------------------------------*/

static lv_obj_t * mode_title_bg, * mode_title_label,
				* mode_dropdown;


/* CHANNELS STATUS BLOCK --------------------*/

// TOTAL FLOW RATE
static lv_obj_t * tfr_title_bg,            * tfr_title_label,
				* tfr_value_bg,            * tfr_value_label,
				* tfr_unit_bg,             * tfr_unit_label;

// FLOW RATE RATIO
static lv_obj_t * frr_title_bg,            * frr_title_label,
				* frr_value_bg,            * frr_value_label;

// TARGET
static lv_obj_t * target_title_bg,         * target_title_label,
				* target_type_bg,          * target_type_label,
				* target_value_bg,         * target_value_label,
				* target_unit_bg,          * target_unit_label;

// FLOW RATE HEADER
static lv_obj_t * flow_rate_title_bg,      * flow_rate_title_label;

// CH1
static lv_obj_t * ch1_name_bg,             * ch1_name_label,
				* ch1_btn,

				* ch1_flow_rate_value_bg,  * ch1_flow_rate_value_label,
				* ch1_flow_rate_unit_bg,   * ch1_flow_rate_unit_label;

// CH2
static lv_obj_t * ch2_name_bg,             * ch2_name_label,
				* ch2_btn,

				* ch2_flow_rate_value_bg,  * ch2_flow_rate_value_label,
				* ch2_flow_rate_unit_bg,   * ch2_flow_rate_unit_label;


/* SETTINGS BLOCK --------------------------*/

static lv_obj_t * settings_btn, * settings_btn_icon,

				* run_btn,            * run_btn_icon,
				* back_btn,           * back_btn_icon,
				* forward_btn,        * forward_btn_icon;



/* Private function prototypes -----------------------------------------------*/

/* SCREEN CREATE FUNCTION ------------------*/
static void mode_block_create(void);
static void status_panel_block_create(void);
static void settings_block_create(void);


/* UPDATE FLOW LABELS ----------------------*/
static void update_ui_flow_value_labels(void);
static void update_ui_flow_unit_labels(void);

/* UPDATE TARGET LABELS --------------------*/
static void update_ui_target_type_label(void);
static void update_ui_target_value_label(void);
static void update_ui_target_unit_label(void);

/* UPDATE MICROFLUIDICS PARAM LABELS -------*/
static void update_ui_tfr_value_label(void);
static void update_ui_tfr_unit_label(void);
static void update_ui_frr_unit_label(void);


/* BUTTON CALLBACKS ------------------------*/
static void settings_btn_event_cb(lv_event_t * e);
static void run_btn_event_cb(lv_event_t * e);
static void back_btn_event_cb(lv_event_t * e);
static void forward_btn_event_cb(lv_event_t * e);
static void ch1_btn_event_cb(lv_event_t * e);
static void ch2_btn_event_cb(lv_event_t * e);

/* DROP-DOWN CALLBACKS ---------------------*/
static void mode_dropdown_event_handler(lv_event_t * e);


/* PUBLIC UI SETTERS -----------------------*/
void run_btn_set_stop__microfluidics(void);


/* MATH ------------------------------------*/
static void get_flow_rates_ml_per_sec(double * response);





void main_screen_create__microfluidics_mode__(void)
{
	screen = lv_obj_create(NULL);

	mode_block_create();            // Mode/Rate block
	status_panel_block_create();    // Main panel block
	settings_block_create();        // Settings block
}


void main_screen_load__microfluidics_mode__(int selected_setting_option)
{
	/* Update screen control variables ---------*/
	previous_screen = current_screen;
	current_screen = SCREEN__MAIN_SCREEN_INJECTION;


	/* UPDATE DROP-DOWN ------------------------*/
	lv_dropdown_set_selected(mode_dropdown, 1);

	/* UPDATE FLOW RATE LABELS -----------------*/
	update_ui_flow_value_labels();

	/* UPDATE FLOW UNIT LABELS -----------------*/
	update_ui_flow_unit_labels();

	/* UPDATE TARGET TYPE LABEL ----------------*/
	update_ui_target_type_label();

	/* UPDATE TARGET VALUE LABEL ---------------*/
	update_ui_target_value_label();

	/* UPDATE TARGET UNIT LABEL ----------------*/
	update_ui_target_unit_label();

	/* UPDATE TFR VALUE LABEL ------------------*/
	update_ui_tfr_value_label();

	/* UPDATE TFR UNIT LABEL -------------------*/
	update_ui_tfr_unit_label();

	/* UPDATE FRR VALUE LABEL ------------------*/
	update_ui_frr_unit_label();


	// Load screen
	lv_screen_load(screen);
}





/* MODE BLOCK ----------------------------------------------------------------*/

static void mode_block_create(void)
{
	/* MODE TITLE BACKGROUND -------------------------------------------------*/
	mode_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(mode_title_bg);
	lv_obj_add_style(mode_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(mode_title_bg, 76, 28);
	lv_obj_set_pos(mode_title_bg, 10, 10);


	/* MODE TITLE LABEL ------------------------------------------------------*/
	mode_title_label = lv_label_create(mode_title_bg);
	lv_obj_remove_style_all(mode_title_label);
	lv_obj_add_style(mode_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(mode_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(mode_title_label, "MODE");
	lv_obj_align(mode_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* MODE DROPDOWN ---------------------------------------------------------*/
	mode_dropdown = lv_dropdown_create(screen);
	lv_dropdown_set_options(mode_dropdown, "INJECTION\n" "MICROFLUIDICS");
	lv_obj_set_size(mode_dropdown, 219, 28);
	lv_obj_set_pos(mode_dropdown, 91, 10);


	// Dropdown closed
	lv_obj_set_style_bg_color(mode_dropdown, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_bg_opa(mode_dropdown, LV_OPA_COVER, LV_PART_MAIN);
	lv_obj_set_style_text_color(mode_dropdown, lv_color_white(), LV_PART_MAIN);
	lv_obj_set_style_text_font(mode_dropdown, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_set_style_border_width(mode_dropdown, 0, LV_PART_MAIN);
	lv_obj_set_style_radius(mode_dropdown, 0, LV_PART_MAIN);
	lv_obj_add_event_cb(mode_dropdown, mode_dropdown_event_handler, LV_EVENT_ALL, NULL);
}



/* STATUS PANEL BLOCK --------------------------------------------------------*/

static void status_panel_block_create(void)
{
	/* =========================================
	 *   FLOW RATE RATIO
	 * ========================================= */

	/* FRR TITLE BACKGROUND --------------------------------------------------*/
	frr_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(frr_title_bg);
	lv_obj_add_style(frr_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(frr_title_bg, 115, 25);
	lv_obj_set_pos(frr_title_bg, 10, 44);


	/* FRR TITLE LABEL -------------------------------------------------------*/
	frr_title_label = lv_label_create(frr_title_bg);
	lv_obj_remove_style_all(frr_title_label);
	lv_obj_add_style(frr_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(frr_title_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(frr_title_label, "FRR (CH1:CH2)");
	lv_obj_align(frr_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* FRR VALUE BACKGROUND --------------------------------------------------*/
	frr_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(frr_value_bg);
	lv_obj_add_style(frr_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_style_border_width(frr_value_bg, 2, LV_PART_MAIN);
	lv_obj_set_style_border_color(frr_value_bg, lv_color_hex(SECONDARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_border_opa(frr_value_bg, LV_OPA_COVER, LV_PART_MAIN);
	lv_obj_set_size(frr_value_bg, 42, 25);
	lv_obj_set_pos(frr_value_bg, 132, 44);


	/* FRR VALUE LABEL -------------------------------------------------------*/
	frr_value_label = lv_label_create(frr_value_bg);
	lv_obj_remove_style_all(frr_value_label);
	lv_obj_add_style(frr_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(frr_value_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_obj_align(frr_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* =========================================
	 *   TOTAL FLOW RATE
	 * ========================================= */


	/* TFR TITLE BACKGROUND --------------------------------------------------*/
	tfr_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(tfr_title_bg);
	lv_obj_add_style(tfr_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(tfr_title_bg, 128, 21);
	lv_obj_set_pos(tfr_title_bg, 182, 44);


	/* TFR TITLE LABEL -------------------------------------------------------*/
	tfr_title_label = lv_label_create(tfr_title_bg);
	lv_obj_remove_style_all(tfr_title_label);
	lv_obj_add_style(tfr_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(tfr_title_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(tfr_title_label, "TOTAL FLOW RATE");
	lv_obj_align(tfr_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TFR VALUE BACKGROUND --------------------------------------------------*/
	tfr_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(tfr_value_bg);
	lv_obj_add_style(tfr_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(tfr_value_bg, 81, 30);
	lv_obj_set_pos(tfr_value_bg, 182, 65);


	/* TFR VALUE LABEL -------------------------------------------------------*/
	tfr_value_label = lv_label_create(tfr_value_bg);
	lv_obj_remove_style_all(tfr_value_label);
	lv_obj_add_style(tfr_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(tfr_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_align(tfr_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TFR UNIT BACKGROUND ---------------------------------------------------*/
	tfr_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(tfr_unit_bg);
	lv_obj_add_style(tfr_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(tfr_unit_bg, 47, 30);
	lv_obj_set_pos(tfr_unit_bg, 263, 65);


	/* TFR UNIT LABEL --------------------------------------------------------*/
	tfr_unit_label = lv_label_create(tfr_unit_bg);
	lv_obj_remove_style_all(tfr_unit_label);
	lv_obj_add_style(tfr_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(tfr_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_obj_align(tfr_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* =========================================
	 *    TARGET
	 * ========================================= */

	/* TARGET TITLE BACKGROUND -----------------------------------------------*/
	target_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(target_title_bg);
	lv_obj_add_style(target_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(target_title_bg, 75, 21);
	lv_obj_set_pos(target_title_bg, 182, 105);


	/* TARGET TITLE LABEL ----------------------------------------------------*/
	target_title_label = lv_label_create(target_title_bg);
	lv_obj_remove_style_all(target_title_label);
	lv_obj_add_style(target_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(target_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(target_title_label, "TARGET:");
	lv_obj_align(target_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TARGET TYPE BACKGROUND ------------------------------------------------*/
	target_type_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(target_type_bg);
	lv_obj_add_style(target_type_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(target_type_bg, 53, 21);
	lv_obj_set_pos(target_type_bg, 257, 105);


	/* TARGET SELECTED MODE LABEL --------------------------------------------*/
	target_type_label = lv_label_create(target_type_bg);
	lv_obj_remove_style_all(target_type_label);
	lv_obj_add_style(target_type_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(target_type_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_obj_align(target_type_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TARGET VALUE BACKGROUND -----------------------------------------------*/
	target_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(target_value_bg);
	lv_obj_add_style(target_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(target_value_bg, 85, 30);
	lv_obj_set_pos(target_value_bg, 182, 126);


	/* TARGET VALUE LABEL ----------------------------------------------------*/
	target_value_label = lv_label_create(target_value_bg);
	lv_obj_remove_style_all(target_value_label);
	lv_obj_add_style(target_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(target_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_align(target_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* TARGET UNIT BACKGROUND ------------------------------------------------*/
	target_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(target_unit_bg);
	lv_obj_add_style(target_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(target_unit_bg, 43, 30);
	lv_obj_set_pos(target_unit_bg, 267, 126);


	/* TARGET UNIT LABEL -----------------------------------------------------*/
	target_unit_label = lv_label_create(target_unit_bg);
	lv_obj_remove_style_all(target_unit_label);
	lv_obj_add_style(target_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(target_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_obj_align(target_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* =========================================
	 *    FLOW RATE HEADER
	 * ========================================= */


	/* FLOW RATE TITLE BACKGROUND --------------------------------------------*/
	flow_rate_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(flow_rate_title_bg);
	lv_obj_add_style(flow_rate_title_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(flow_rate_title_bg, 164, 17);
	lv_obj_set_pos(flow_rate_title_bg, 10, 79);


	/* FLOW RATE TITLE LABEL -------------------------------------------------*/
	flow_rate_title_label = lv_label_create(flow_rate_title_bg);
	lv_obj_remove_style_all(flow_rate_title_label);
	lv_obj_add_style(flow_rate_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(flow_rate_title_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(flow_rate_title_label, "FLOW RATE");
	lv_obj_align(flow_rate_title_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* =========================================
	 *    CHANNEL 1
	 * ========================================= */

	/* CH1 NAME BACKGROUND ---------------------------------------------------*/
	ch1_name_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_name_bg);
	lv_obj_add_style(ch1_name_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_name_bg, 28, 24);
	lv_obj_set_pos(ch1_name_bg, 10, 101);


	/* CH1 NAME LABEL --------------------------------------------------------*/
	ch1_name_label = lv_label_create(ch1_name_bg);
	lv_obj_remove_style_all(ch1_name_label);
	lv_obj_add_style(ch1_name_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_name_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(ch1_name_label, "CH1");
	lv_obj_align(ch1_name_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 FLOW RATE VALUE BACKGROUND ----------------------------------------*/
	ch1_flow_rate_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_flow_rate_value_bg);
	lv_obj_add_style(ch1_flow_rate_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_flow_rate_value_bg, 87, 25);
	lv_obj_set_pos(ch1_flow_rate_value_bg, 43, 101);


	/* CH1 FLOW RATE VALUE LABEL ---------------------------------------------*/
	ch1_flow_rate_value_label = lv_label_create(ch1_flow_rate_value_bg);
	lv_obj_remove_style_all(ch1_flow_rate_value_label);
	lv_obj_add_style(ch1_flow_rate_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_flow_rate_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_label_set_text(ch1_flow_rate_value_label, "0.0");
	lv_obj_align(ch1_flow_rate_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 FLOW RATE UNIT BACKGROUND -----------------------------------------*/
	ch1_flow_rate_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_flow_rate_unit_bg);
	lv_obj_add_style(ch1_flow_rate_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_flow_rate_unit_bg, 44, 25);
	lv_obj_set_pos(ch1_flow_rate_unit_bg, 130, 101);


	/* CH1 FLOW RATE UNIT LABEL ----------------------------------------------*/
	ch1_flow_rate_unit_label = lv_label_create(ch1_flow_rate_unit_bg);
	lv_obj_remove_style_all(ch1_flow_rate_unit_label);
	lv_obj_add_style(ch1_flow_rate_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_flow_rate_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_obj_align(ch1_flow_rate_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH1 BTN BACKGROUND ----------------------------------------------------*/
	ch1_btn = lv_button_create(screen);
	lv_obj_remove_style_all(ch1_btn);
	lv_obj_set_style_bg_opa(ch1_btn, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(ch1_btn, 164, 25);
	lv_obj_set_pos(ch1_btn, 10, 101);
	lv_obj_add_event_cb(ch1_btn, ch1_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* =========================================
	 *    CHANNEL 2
	 * ========================================= */

	/* CH2 NAME BACKGROUND ---------------------------------------------------*/
	ch2_name_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_name_bg);
	lv_obj_add_style(ch2_name_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_name_bg, 28, 25);
	lv_obj_set_pos(ch2_name_bg, 10, 131);


	/* CH2 NAME LABEL --------------------------------------------------------*/
	ch2_name_label = lv_label_create(ch2_name_bg);
	lv_obj_remove_style_all(ch2_name_label);
	lv_obj_add_style(ch2_name_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_name_label, &lv_font_montserrat_bold_12, LV_PART_MAIN);
	lv_label_set_text(ch2_name_label, "CH2");
	lv_obj_align(ch2_name_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);

	/* CH2 FLOW RATE VALUE BACKGROUND ----------------------------------------*/
	ch2_flow_rate_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_flow_rate_value_bg);
	lv_obj_add_style(ch2_flow_rate_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_flow_rate_value_bg, 87, 25);
	lv_obj_set_pos(ch2_flow_rate_value_bg, 43, 131);


	/* CH2 FLOW RATE VALUE LABEL ---------------------------------------------*/
	ch2_flow_rate_value_label = lv_label_create(ch2_flow_rate_value_bg);
	lv_obj_remove_style_all(ch2_flow_rate_value_label);
	lv_obj_add_style(ch2_flow_rate_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_flow_rate_value_label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_align(ch2_flow_rate_value_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 FLOW RATE UNIT BACKGROUND -----------------------------------------*/
	ch2_flow_rate_unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_flow_rate_unit_bg);
	lv_obj_add_style(ch2_flow_rate_unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_flow_rate_unit_bg, 44, 25);
	lv_obj_set_pos(ch2_flow_rate_unit_bg, 130, 131);


	/* CH2 FLOW RATE UNIT LABEL ----------------------------------------------*/
	ch2_flow_rate_unit_label = lv_label_create(ch2_flow_rate_unit_bg);
	lv_obj_remove_style_all(ch2_flow_rate_unit_label);
	lv_obj_add_style(ch2_flow_rate_unit_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_flow_rate_unit_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_obj_align(ch2_flow_rate_unit_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


	/* CH2 BTN BACKGROUND ----------------------------------------------------*/
	ch2_btn = lv_button_create(screen);
	lv_obj_remove_style_all(ch2_btn);
	lv_obj_set_style_bg_opa(ch2_btn, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_set_size(ch2_btn, 164, 25);
	lv_obj_set_pos(ch2_btn, 10, 131);
	lv_obj_add_event_cb(ch2_btn, ch2_btn_event_cb, LV_EVENT_CLICKED, NULL);
}



/* SETTINGS BLOCK ------------------------------------------------------------*/

static void settings_block_create(void)
{
	/* =========================================
	 *    SETTINGS BUTTONS
	 * ========================================= */


	/* SETTINGS BUTTON BACKGROUND --------------------------------------------*/
	settings_btn = lv_button_create(screen);
	lv_obj_add_style(settings_btn, &secondary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(settings_btn, 60, 64);
	lv_obj_set_pos(settings_btn, 250, 166);
	lv_obj_add_event_cb(settings_btn, settings_btn_event_cb, LV_EVENT_CLICKED, NULL);

	/* SETTING BUTTON ICON BACKGROUND ----------------------------------------*/
    settings_btn_icon = lv_label_create(settings_btn);
    lv_obj_remove_style_all(settings_btn_icon);
    lv_obj_add_style(settings_btn_icon, &white_text_style, LV_PART_MAIN);
    lv_obj_set_style_text_font(settings_btn_icon, &lv_font_montserrat_32, LV_PART_MAIN);
	lv_label_set_text(settings_btn_icon, LV_SYMBOL_SETTINGS);
    lv_obj_center(settings_btn_icon);


	/* =========================================
	 *    CONTROL BUTTONS
	 * ========================================= */


	/* BACK BUTTON BACKGROUND ------------------------------------------------*/
	back_btn = lv_button_create(screen);
	lv_obj_add_style(back_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(back_btn, 70, 64);
	lv_obj_set_pos(back_btn, 10, 166);
	lv_obj_add_event_cb(back_btn, back_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* BACK BUTTON ICON ------------------------------------------------------*/
	back_btn_icon = lv_label_create(back_btn);
	lv_obj_add_style(back_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(back_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(back_btn_icon, LV_SYMBOL_PREV);
	lv_obj_center(back_btn_icon);


	/* RUN BUTTON BACKGROUND -------------------------------------------------*/
	run_btn = lv_button_create(screen);
	lv_obj_add_style(run_btn, &red_bg_style, LV_PART_MAIN);
	lv_obj_set_size(run_btn, 70, 64);
	lv_obj_set_pos(run_btn, 90, 166);
	lv_obj_add_event_cb(run_btn, run_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* RUN BUTTON ICON -------------------------------------------------------*/
	run_btn_icon = lv_label_create(run_btn);
	lv_obj_add_style(run_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(run_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(run_btn_icon, LV_SYMBOL_PLAY);
	lv_obj_center(run_btn_icon);


	/* FORWARD BUTTON BACKGROUND ---------------------------------------------*/
	forward_btn = lv_button_create(screen);
	lv_obj_add_style(forward_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(forward_btn, 70, 64);
	lv_obj_set_pos(forward_btn, 170, 166);
	lv_obj_add_event_cb(forward_btn, forward_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* FORWARD BUTTON ICON ---------------------------------------------------*/
	forward_btn_icon = lv_label_create(forward_btn);
	lv_obj_add_style(forward_btn_icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(forward_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(forward_btn_icon, LV_SYMBOL_NEXT);
	lv_obj_center(forward_btn_icon);
}



/* =========================================
 *    EVENT CALLBACK FUNCTIONS
 * ========================================= */


/* BUTTONS -------------------------------------------------------------------*/

static void settings_btn_event_cb(lv_event_t * e)
{
	settings_screen_load(SETTING_OPTION__NO_OPTION);
}



/* RUN BUTTON ------------------------------*/

static void run_btn_event_cb(lv_event_t * e)
{
	if(run_btn == NULL || run_btn_icon == NULL)
		return;

	// Update ch1_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);

		switch(channel_state_uf)
		{
		// CHANNEL STATE = INFUSING
		case CHANNEL_STATE__INFUSING:
			channel_state_uf = CHANNEL_STATE__STOPPED;         // Update channel state
			lv_label_set_text(run_btn_icon, LV_SYMBOL_PLAY);   // Update button icon
			break;

		// CHANNEL STATE = GO BACKWARD
		case CHANNEL_STATE__GO_BACKWARD:
			channel_state_uf = CHANNEL_STATE__PAUSED;          // Update channel state
			lv_label_set_text(run_btn_icon, LV_SYMBOL_PLAY);   // Update button icon
			break;

		// CHANNEL STATE = GO FORWARD
		case CHANNEL_STATE__GO_FORWARD:
			channel_state_uf = CHANNEL_STATE__PAUSED;          // Update channel state
			lv_label_set_text(run_btn_icon, LV_SYMBOL_PLAY);   // Update button icon
			break;

		// CHANNEL STATE = PAUSED
		case CHANNEL_STATE__PAUSED:
			channel_state_uf = CHANNEL_STATE__INFUSING;        // Update channel state
			lv_label_set_text(run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon
			break;

		// CHANNEL STATE = STOPPED
		case CHANNEL_STATE__STOPPED:
			channel_state_uf = CHANNEL_STATE__INFUSING;           // Update channel state
			lv_label_set_text(run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon
			break;

		default:
			break;
		}

		uf_params.state = channel_state_uf;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* BACK BUTTON -----------------------------*/

static void back_btn_event_cb(lv_event_t * e)
{
	lv_label_set_text(run_btn_icon, LV_SYMBOL_PAUSE);     // Update button icon

	// Update uf_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_uf = CHANNEL_STATE__GO_BACKWARD;        // Update channel state
		uf_params.state = channel_state_uf;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* FORWARD BUTTON --------------------------*/

static void forward_btn_event_cb(lv_event_t * e)
{
	lv_label_set_text(run_btn_icon, LV_SYMBOL_PAUSE);     // Update button icon

	// Update uf_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_uf = CHANNEL_STATE__GO_FORWARD;         // Update channel state
		uf_params.state = channel_state_uf;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}




/* CH1 STATUS BUTTON -----------------------*/

static void ch1_btn_event_cb(lv_event_t * e)
{
//	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
}



/* CH2 STATUS BUTTON -----------------------*/

static void ch2_btn_event_cb(lv_event_t * e)
{
//	lv_obj_set_style_bg_color(lv_screen_active(), lv_palette_main(LV_PALETTE_PINK), LV_PART_MAIN);
}



/* DROPDOWN ------------------------------------------------------------------*/

static void mode_dropdown_event_handler(lv_event_t * e)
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

        switch (sel)
        {
        // INJECTION
        case 0:

        	/* UPDATE OPERATION MODE -------------------*/
			current_operation_mode = PUMP_MODE__INJECTION;


			/* UPDATE RUN BUTTON ICON ------------------*/
        	lv_label_set_text(run_btn_icon, LV_SYMBOL_PLAY);


        	/* RESET CONTROL VARIABLES -----------------*/

			// MICROFLUIDCS
			current_target_type_uf = TARGET__VOLUME;
			current_target_value_uf= 0.0;
			current_target_unit_uf = UNIT__ML;

			// CHANNEL 1
			channel_state_ch1 = CHANNEL_STATE__STOPPED;

			current_flow_rate_ch1 = 0.0;
			current_flow_unit_ch1 = UNIT__ML_PER_MIN;

			current_target_type_ch1 = TARGET__VOLUME;
			current_target_value_ch1= 0.0;
			current_target_unit_ch1 = UNIT__ML;

			current_syringe_diameter_ch1 = 14.5;

			// CHANNEL 2
			channel_state_ch2 = CHANNEL_STATE__STOPPED;

			current_flow_rate_ch2 = 0.0;
			current_flow_unit_ch2 = UNIT__ML_PER_MIN;

			current_target_type_ch2 = TARGET__VOLUME;
			current_target_value_ch2= 0.0;
			current_target_unit_ch2 = UNIT__ML;

			current_syringe_diameter_ch2 = 14.5;

        	main_screen_load__injection_mode__(SETTING_OPTION__NO_OPTION);
        	break;

        // MICROFLUIDICS
        case 1:
        	break;
        }
    }
}



/* =========================================
 *    PUBLIC UI SETTERS
 * ========================================= */


/* RUN BUTTON -------------------------------*/

void run_btn_set_stop__microfluidics(void)
{
	if(run_btn == NULL || run_btn_icon == NULL)
		return;

	// Update uf_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_uf = CHANNEL_STATE__STOPPED;
		osMutexRelease(channels_info_mutex_handle);
	}

	{
		osMutexAcquire(lvgl_mutex_handle, osWaitForever);
		lv_label_set_text(run_btn_icon, LV_SYMBOL_PLAY);       // Update button icon
		osMutexRelease(lvgl_mutex_handle);
	}
}



/* =========================================
 *    PRIVATE UI SETTERS
 * ========================================= */


/* UPDATE FLOW RATE LABELS ---------------------------------------------------*/

static void update_ui_flow_value_labels(void)
{
	if (ch1_flow_rate_value_label == NULL || ch2_flow_rate_value_label == NULL)
		return;

	double flow_rates[2] = {0.0, 0.0};
	char str[10];

	get_flow_rates_ml_per_sec(flow_rates);
	current_flow_rate_ch1 = flow_rates[0];
	current_flow_rate_ch2 = flow_rates[1];

	switch (current_tfr_unit)
	{
		case UNIT__ML_PER_SEC:
		{
			// Nothing do to
			break;
		}

		case UNIT__ML_PER_MIN:
		{
			current_flow_rate_ch1 = current_flow_rate_ch1 * 60.0;
			current_flow_rate_ch2 = current_flow_rate_ch2 * 60.0;
			break;
		}

		case UNIT__ML_PER_HOUR:
		{
			current_flow_rate_ch1 = current_flow_rate_ch1 * 3600.0;
			current_flow_rate_ch2 = current_flow_rate_ch2 * 3600.0;
			break;
		}

		case UNIT__UL_PER_SEC:
		{
			current_flow_rate_ch1 = current_flow_rate_ch1 * 1000.0;
			current_flow_rate_ch2 = current_flow_rate_ch2 * 1000.0;
			break;
		}

		case UNIT__UL_PER_MIN:
		{
			current_flow_rate_ch1 = current_flow_rate_ch1 * 1000.0 * 60.0;
			current_flow_rate_ch2 = current_flow_rate_ch2 * 1000.0 * 60.0;
			break;
		}

		case UNIT__UL_PER_HOUR:
		{
			current_flow_rate_ch1 = current_flow_rate_ch1 * 1000.0 * 3600.0;
			current_flow_rate_ch2 = current_flow_rate_ch2 * 1000.0 * 3600.0;
			break;
		}

		default:
			break;
	}


	// CHANNEL 1
	if (current_flow_rate_ch1 == 0.0)
		snprintf(str, sizeof(str), "%.1f", current_flow_rate_ch1);
	else
		snprintf(str, sizeof(str),"%.4f", current_flow_rate_ch1);
	lv_label_set_text(ch1_flow_rate_value_label, str);


	// CHANNEL 2
	if (current_flow_rate_ch2 == 0.0)
		snprintf(str, sizeof(str), "%.1f", current_flow_rate_ch2);
	else
		snprintf(str, sizeof(str), "%.4f", current_flow_rate_ch2);
	lv_label_set_text(ch2_flow_rate_value_label, str);
}


/* UPDATE FLOW UNIT LABELS ---------------------------------------------------*/

static void update_ui_flow_unit_labels(void)
{
	if (ch1_flow_rate_unit_label == NULL || ch2_flow_rate_unit_label == NULL)
		return;

	// CHANNEL 1
	switch (current_flow_unit_ch1)
	{
		case UNIT__UL_PER_HOUR: lv_label_set_text(ch1_flow_rate_unit_label, "uL/hour"); break;
		case UNIT__UL_PER_MIN:  lv_label_set_text(ch1_flow_rate_unit_label, "uL/min");  break;
		case UNIT__UL_PER_SEC:  lv_label_set_text(ch1_flow_rate_unit_label, "uL/sec");  break;
		case UNIT__ML_PER_HOUR: lv_label_set_text(ch1_flow_rate_unit_label, "mL/hour"); break;
		case UNIT__ML_PER_MIN:  lv_label_set_text(ch1_flow_rate_unit_label, "mL/min");  break;
		case UNIT__ML_PER_SEC:  lv_label_set_text(ch1_flow_rate_unit_label, "mL/sec");  break;
		default: break;
	}

	// CHANNEL 2
	switch (current_flow_unit_ch2)
	{
		case UNIT__UL_PER_HOUR: lv_label_set_text(ch2_flow_rate_unit_label, "uL/hour"); break;
		case UNIT__UL_PER_MIN:  lv_label_set_text(ch2_flow_rate_unit_label, "uL/min");  break;
		case UNIT__UL_PER_SEC:  lv_label_set_text(ch2_flow_rate_unit_label, "uL/sec");  break;
		case UNIT__ML_PER_HOUR: lv_label_set_text(ch2_flow_rate_unit_label, "mL/hour"); break;
		case UNIT__ML_PER_MIN:  lv_label_set_text(ch2_flow_rate_unit_label, "mL/min");  break;
		case UNIT__ML_PER_SEC:  lv_label_set_text(ch2_flow_rate_unit_label, "mL/sec");  break;
		default: break;
	}
}


/* UPDATE TARGET TYPE LABEL --------------------------------------------------*/

static void update_ui_target_type_label(void)
{
	if (target_type_label == NULL)
		return;

	// MICROFLUIDICS
	switch (current_target_type_uf)
	{
		case TARGET__VOLUME: lv_label_set_text(target_type_label, "VOLUME"); break;
		case TARGET__TIME:   lv_label_set_text(target_type_label, "TIME");   break;
		default: break;
	}
}


/* UPDATE TARGET VALUE LABEL -------------------------------------------------*/

static void update_ui_target_value_label(void)
{
	if (target_value_label == NULL)
		return;

	char str[10];

	if (current_target_value_uf == 0.0)
		snprintf(str, sizeof(str), "%.1f", current_target_value_uf);
	else
		snprintf(str, sizeof(str),"%.4f", current_target_value_uf);
	lv_label_set_text(target_value_label, str);
}


/* UPDATE TARGET UNIT LABEL --------------------------------------------------*/

static void update_ui_target_unit_label(void)
{
	if (target_unit_label == NULL)
		return;

	switch (current_target_unit_uf)
	{
		case UNIT__UL:   lv_label_set_text(target_unit_label, "uL");   break;
		case UNIT__ML:   lv_label_set_text(target_unit_label, "mL");   break;
		case UNIT__HOUR: lv_label_set_text(target_unit_label, "hour"); break;
		case UNIT__MIN:  lv_label_set_text(target_unit_label, "min");  break;
		case UNIT__SEC:  lv_label_set_text(target_unit_label, "sec");  break;
		default: break;
	}
}


/* UPDATE TFR VALUE LABEL ----------------------------------------------------*/

static void update_ui_tfr_value_label(void)
{
	if (tfr_value_label == NULL)
		return;

	char str[10];

	if (current_tfr == 0.0)
		snprintf(str, sizeof(str), "%.1f", current_tfr);
	else
		snprintf(str, sizeof(str),"%.4f", current_tfr);
	lv_label_set_text(tfr_value_label, str);
}


/* UPDATE TFR UNIT LABELS ----------------------------------------------------*/

static void update_ui_tfr_unit_label(void)
{
	if (tfr_unit_label == NULL)
		return;

	// MICROFLUIDICS
	switch (current_tfr_unit)
	{
		case UNIT__UL_PER_HOUR: lv_label_set_text(tfr_unit_label, "uL/hour"); break;
		case UNIT__UL_PER_MIN:  lv_label_set_text(tfr_unit_label, "uL/min");  break;
		case UNIT__UL_PER_SEC:  lv_label_set_text(tfr_unit_label, "uL/sec");  break;
		case UNIT__ML_PER_HOUR: lv_label_set_text(tfr_unit_label, "mL/hour"); break;
		case UNIT__ML_PER_MIN:  lv_label_set_text(tfr_unit_label, "mL/min");  break;
		case UNIT__ML_PER_SEC:  lv_label_set_text(tfr_unit_label, "mL/sec");  break;
		default: break;
	}
}


/* UPDATE FRR UNIT LABELS ----------------------------------------------------*/

static void update_ui_frr_unit_label(void)
{
	if (frr_value_label == NULL)
		return;

	char str[10];
	snprintf(str, sizeof(str), "%d:%d", current_frr.ch1, current_frr.ch2);

	lv_label_set_text(frr_value_label, str);
}



/* =========================================
 *    FLOW RATE MATH
 * ========================================= */

/* EVALUATE FLOW RATES FROM TOTAL FLOW RATE ----------------------------------*/

static void get_flow_rates_ml_per_sec(double * response)
{
	// Convert flow rate to mL/sec
	double flow_rate_ml_per_s =
		convert_to_ml_per_sec(current_tfr, current_tfr_unit);

	// Get current FRR
	frr_t flow_rate_ratio_;
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		flow_rate_ratio_ = current_frr;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Get alpha
	double alpha = ((double)flow_rate_ratio_.ch1 / (double)flow_rate_ratio_.ch2);

	// Get flow rate to channel 1 in ml/sec
	double flow_rate_ch1_ml_per_s = flow_rate_ml_per_s * (alpha / (alpha + 1));
	response[0] = flow_rate_ch1_ml_per_s;

	// Get flow rate to channel 2 in ml/sec
	double flow_rate_ch2_ml_per_s = flow_rate_ml_per_s * (1 / (alpha + 1));
	response[1] = flow_rate_ch2_ml_per_s;
}
