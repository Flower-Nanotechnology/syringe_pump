/*
 ******************************************************************************
 * @file           : main_screen_injection_mode.c
 * @brief          : Main screen creation, stylization and load functions.
 * 					 MODE: Injection
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2026
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <injection/main_screen_injection_mode.h>


/* Private includes ----------------------------------------------------------*/

#include <cmsis_os.h>

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Screen
#include <general/settings_screen.h>                        // settings button
#include <microfluidics/main_screen_microfluidics_mode.h>   // Mode drop-down

// Styles
#include <solid_color_bg_styles.h>
#include <text_styles.h>
#include <colors.h>

// Font
#include <fonts_config.h>

// System
#include <type_defines.h>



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
extern motor_params_t ch1_params;
extern motor_params_t ch2_params;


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


/* FLAG: RUN AGAIN --------------------------*/
extern int run_ch1;
extern int run_ch2;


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

// CH1
static lv_obj_t * ch1_name_bg,                 * ch1_name_label,
				* ch1_btn,

				* ch1_flow_rate_title_bg,      * ch1_flow_rate_title_label,
				* ch1_flow_rate_value_bg,      * ch1_flow_rate_value_label,
				* ch1_flow_rate_unit_bg,       * ch1_flow_rate_unit_label,

				* ch1_target_title_bg,         * ch1_target_title_label,
				* ch1_target_type_bg,          * ch1_target_type_label,
				* ch1_target_value_bg,         * ch1_target_value_label,
				* ch1_target_unit_bg,          * ch1_target_unit_label;

// CH2
static lv_obj_t * ch2_name_bg,                 * ch2_name_label,
				* ch2_btn,

				* ch2_flow_rate_title_bg,      * ch2_flow_rate_title_label,
				* ch2_flow_rate_value_bg,      * ch2_flow_rate_value_label,
				* ch2_flow_rate_unit_bg,       * ch2_flow_rate_unit_label,

				* ch2_target_title_bg,         * ch2_target_title_label,
				* ch2_target_type_bg,          * ch2_target_type_label,
				* ch2_target_value_bg,         * ch2_target_value_label,
				* ch2_target_unit_bg,          * ch2_target_unit_label;


/* SETTINGS BLOCK --------------------------*/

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

/* SCREEN CREATE FUNCTION ------------------*/
static void mode_block_create(void);
static void status_panel_block_create(void);
static void settings_block_create(void);


/* UPDATE FLOW LABELS ----------------------*/
static void update_ui_flow_value_labels(void);
static void update_ui_flow_unit_labels(void);

/* UPDATE TARGET LABELS --------------------*/
static void update_ui_target_type_labels(void);
static void update_ui_target_value_labels(void);
static void update_ui_target_unit_labels(void);


/* BUTTON CALLBACKS ------------------------*/
static void settings_btn_event_cb(lv_event_t * e);
static void ch1_run_btn_event_cb(lv_event_t * e);
static void ch1_back_btn_event_cb(lv_event_t * e);
static void ch1_forward_btn_event_cb(lv_event_t * e);
static void ch2_run_btn_event_cb(lv_event_t * e);
static void ch2_back_btn_event_cb(lv_event_t * e);
static void ch2_forward_btn_event_cb(lv_event_t * e);
static void ch1_btn_event_cb(lv_event_t * e);
static void ch2_btn_event_cb(lv_event_t * e);

/* DROP-DOWN CALLBACKS ---------------------*/
static void mode_dropdown_event_handler(lv_event_t * e);


/* PUBLIC UI SETTERS -----------------------*/
void ch1_run_btn_set_stop__injection(void);
void ch2_run_btn_set_stop__injection(void);





void main_screen_create__injection_mode__(void)
{
	screen = lv_obj_create(NULL);

	mode_block_create();            // Mode/Rate block
	status_panel_block_create();    // Main panel block
	settings_block_create();        // Settings block
}


void main_screen_load__injection_mode__(int selected_setting_option)
{
	{	// TODO adicionar mutex

		/* Update screen control variables ---------*/
		previous_screen = current_screen;
		current_screen = SCREEN__MAIN_SCREEN_INJECTION;
	}


	/* UPDATE DROP-DOWN ------------------------*/
	lv_dropdown_set_selected(mode_dropdown, 0);

	/* UPDATE FLOW RATE LABELS -----------------*/
	update_ui_flow_value_labels();

	/* UPDATE FLOW UNIT LABELS -----------------*/
	update_ui_flow_unit_labels();

	/* UPDATE TARGET TYPE LABELS ---------------*/
	update_ui_target_type_labels();

	/* UPDATE TARGET VALUE LABELS --------------*/
	update_ui_target_value_labels();

	/* UPDATE TARGET UNIT LABELS ---------------*/
	update_ui_target_unit_labels();


	// Load screen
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



/* STATUS PANEL BLOCK --------------------------------------------------------------------*/

static void status_panel_block_create(void)
{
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
	ch1_target_type_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch1_target_type_bg);
	lv_obj_add_style(ch1_target_type_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch1_target_type_bg, 54, 17);
	lv_obj_set_pos(ch1_target_type_bg, 256, 48);


	/* CH1 TARGET SELECTED MODE LABEL --------------------------------------------*/
	ch1_target_type_label = lv_label_create(ch1_target_type_bg);
	lv_obj_remove_style_all(ch1_target_type_label);
	lv_obj_add_style(ch1_target_type_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch1_target_type_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch1_target_type_label, "Time");
	lv_obj_align(ch1_target_type_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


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
	ch2_target_type_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(ch2_target_type_bg);
	lv_obj_add_style(ch2_target_type_bg, &primary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(ch2_target_type_bg, 54, 17);
	lv_obj_set_pos(ch2_target_type_bg, 256, 107);


	/* CH2 TARGET SELECTED MODE LABEL --------------------------------------------*/
	ch2_target_type_label = lv_label_create(ch2_target_type_bg);
	lv_obj_remove_style_all(ch2_target_type_label);
	lv_obj_add_style(ch2_target_type_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(ch2_target_type_label, &lv_font_montserrat_bold_10, LV_PART_MAIN);
	lv_label_set_text(ch2_target_type_label, "Volume");
	lv_obj_align(ch2_target_type_label, LV_ALIGN_CENTER, 0, LV_PART_MAIN);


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
	lv_obj_set_style_text_font(ch2_forward_btn_icon,  &lv_font_montserrat_22, LV_PART_MAIN);
	lv_label_set_text(ch2_forward_btn_icon, LV_SYMBOL_NEXT);
	lv_obj_center(ch2_forward_btn_icon);
}



/* =========================================
 *    EVENT CALLBACK FUNCTIONS
 * ========================================= */


/* BUTTONS -----------------------------------------------------------------------*/


/* SETTINGS BUTTON -------------------------*/

static void settings_btn_event_cb(lv_event_t * e)
{
	settings_screen_load(SETTING_OPTION__NO_OPTION);
}



/* CH1 RUN BUTTON --------------------------*/

static void ch1_run_btn_event_cb(lv_event_t * e)
{
	if(ch1_run_btn == NULL || ch1_run_btn_icon == NULL)
		return;

	// Update ch1_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);

		switch(channel_state_ch1)
		{
		// CHANNEL STATE = INFUSING
		case CHANNEL_STATE__INFUSING:
			channel_state_ch1 = CHANNEL_STATE__PAUSED;                // Update channel state
			lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);       // Update button icon
			break;

		// CHANNEL STATE = GO BACKWARD
		case CHANNEL_STATE__GO_BACKWARD:
			channel_state_ch1 = CHANNEL_STATE__PAUSED;                // Update channel state
			lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);       // Update button icon
			break;

		// CHANNEL STATE = GO FORWARD
		case CHANNEL_STATE__GO_FORWARD:
			channel_state_ch1 = CHANNEL_STATE__PAUSED;                // Update channel state
			lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);       // Update button icon
			break;

		// CHANNEL STATE = PAUSED
		case CHANNEL_STATE__PAUSED:
			channel_state_ch1 = CHANNEL_STATE__INFUSING;           // Update channel state
			lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon
			break;

		// CHANNEL STATE = STOPPED
		case CHANNEL_STATE__STOPPED:
			channel_state_ch1 = CHANNEL_STATE__INFUSING;           // Update channel state
			lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon
			break;

		default:
			break;
		}

		ch1_params.state = channel_state_ch1;
		run_ch1 = 1;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* CH1 BACK BUTTON -------------------------*/

static void ch1_back_btn_event_cb(lv_event_t * e)
{
	lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon

	// Update ch1_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_ch1 = CHANNEL_STATE__GO_BACKWARD;        // Update channel state
		ch1_params.state = channel_state_ch1;
		run_ch1 = 1;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* CH2 FORWARD BUTTON ----------------------*/

static void ch1_forward_btn_event_cb(lv_event_t * e)
{
	lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon

	// Update ch1_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_ch1 = CHANNEL_STATE__GO_FORWARD;         // Update channel state
		ch1_params.state = channel_state_ch1;
		run_ch1 = 1;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* CH2 RUN BUTTON --------------------------*/

static void ch2_run_btn_event_cb(lv_event_t * e)
{
	if(ch2_run_btn == NULL || ch2_run_btn_icon == NULL)
		return;

	// Update ch2_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);

		switch(channel_state_ch2)
		{
		// CHANNEL STATE = INFUSING
		case CHANNEL_STATE__INFUSING:
			channel_state_ch2 = CHANNEL_STATE__PAUSED;             // Update channel state
			lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);   // Update button icon
			break;

		// CHANNEL STATE = GO BACKWARD
		case CHANNEL_STATE__GO_BACKWARD:
			channel_state_ch2 = CHANNEL_STATE__PAUSED;             // Update channel state
			lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);   // Update button icon
			break;

		// CHANNEL STATE = GO FORWARD
		case CHANNEL_STATE__GO_FORWARD:
			channel_state_ch2 = CHANNEL_STATE__PAUSED;             // Update channel state
			lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);   // Update button icon
			break;

		// CHANNEL STATE = PAUSED
		case CHANNEL_STATE__PAUSED:
			channel_state_ch2 = CHANNEL_STATE__INFUSING;           // Update channel state
			lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon
			break;

		// CHANNEL STATE = STOPPED
		case CHANNEL_STATE__STOPPED:
			channel_state_ch2 = CHANNEL_STATE__INFUSING;           // Update channel state
			lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon
			break;

		default:
			break;
		}

		ch2_params.state = channel_state_ch2;
		run_ch2 = 1;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* CH1 BACK BUTTON -------------------------*/

static void ch2_back_btn_event_cb(lv_event_t * e)
{
	lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon

	// Update ch2_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_ch2 = CHANNEL_STATE__GO_BACKWARD;        // Update channel state
		ch2_params.state = channel_state_ch2;
		run_ch2 = 1;
		osMutexRelease(channels_info_mutex_handle);
	}

	// Wake motor control thread up
	osThreadFlagsSet(motor_control_task_handle, 0x01);
}



/* CH2 FORWARD BUTTON ----------------------*/

static void ch2_forward_btn_event_cb(lv_event_t * e)
{
	lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PAUSE);  // Update button icon

	// Update ch2_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_ch2 = CHANNEL_STATE__GO_FORWARD;         // Update channel state
		ch2_params.state = channel_state_ch2;
		run_ch2 = 1;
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



/* DROPDOWN ----------------------------------------------------------------------*/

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
        	break;

        // MICROFLUIDICS
        case 1:

        	/* UPDATE OPERATION MODE -------------------*/
			current_operation_mode = PUMP_MODE__MICROFLUIDICS;


			/* UPDATE RUN BUTTON ICON ------------------*/
        	lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);
        	lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);


			/* RESET CONTROL VARIABLES -----------------*/

			// MICROFLUIDCS
			channel_state_uf = CHANNEL_STATE__STOPPED;

			current_tfr = 0.0;
			current_tfr_unit = UNIT__ML_PER_MIN;

			current_target_type_uf = TARGET__VOLUME;
			current_target_value_uf= 0.0;
			current_target_unit_uf = UNIT__ML;

			current_frr.ch1 = 1;
			current_frr.ch2 = 1;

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

        	main_screen_load__microfluidics_mode__(SETTING_OPTION__NO_OPTION);
        	break;
        }
    }
}



/* =========================================
 *    PUBLIC UI SETTERS
 * ========================================= */


/* CH1 RUN BUTTON ---------------------------*/

void ch1_run_btn_set_stop__injection(void)
{
	if(ch1_run_btn == NULL || ch1_run_btn_icon == NULL)
		return;

	// Update ch1_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_ch1 = CHANNEL_STATE__STOPPED;
		osMutexRelease(channels_info_mutex_handle);
	}

	{
		osMutexAcquire(lvgl_mutex_handle, osWaitForever);
		lv_label_set_text(ch1_run_btn_icon, LV_SYMBOL_PLAY);       // Update button icon
		osMutexRelease(lvgl_mutex_handle);
	}
}


/* CH2 RUN BUTTON ---------------------------*/

void ch2_run_btn_set_stop__injection(void)
{
	if(ch2_run_btn == NULL || ch2_run_btn_icon == NULL)
		return;

	// Update ch1_params global obj
	{
		osMutexAcquire(channels_info_mutex_handle, osWaitForever);
		channel_state_ch2 = CHANNEL_STATE__STOPPED;
		osMutexRelease(channels_info_mutex_handle);
	}

	{
		osMutexAcquire(lvgl_mutex_handle, osWaitForever);
		lv_label_set_text(ch2_run_btn_icon, LV_SYMBOL_PLAY);       // Update button icon
		osMutexRelease(lvgl_mutex_handle);
	}
}


/* =========================================
 *    PRIVATE UI SETTERS
 * ========================================= */

/* UPDATE FLOW RATE LABELS -------------------------------------------------------*/

static void update_ui_flow_value_labels(void)
{
	if (ch1_flow_rate_value_label == NULL || ch2_flow_rate_value_label == NULL)
		return;

	char str[10];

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


/* UPDATE FLOW UNIT LABELS -------------------------------------------------------*/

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


/* UPDATE TARGET TYPE LABELS -----------------------------------------------------*/

static void update_ui_target_type_labels(void)
{
	if (ch1_target_type_label == NULL || ch2_target_type_label == NULL)
		return;

	// CHANNEL 1
	switch (current_target_type_ch1)
	{
		case TARGET__VOLUME: lv_label_set_text(ch1_target_type_label, "VOLUME"); break;
		case TARGET__TIME:   lv_label_set_text(ch1_target_type_label, "TIME");   break;
		default: break;
	}

	// CHANNEL 2
	switch (current_target_type_ch2)
	{
		case TARGET__VOLUME: lv_label_set_text(ch2_target_type_label, "VOLUME"); break;
		case TARGET__TIME:   lv_label_set_text(ch2_target_type_label, "TIME");   break;
		default: break;
	}
}


/* UPDATE TARGET VALUE LABELS ----------------------------------------------------*/

static void update_ui_target_value_labels(void)
{
	if (ch1_target_value_label == NULL || ch2_target_value_label == NULL)
		return;

	char str[10];

	// CHANNEL 1
	if (current_target_value_ch1 == 0.0)
		snprintf(str, sizeof(str), "%.1f", current_target_value_ch1);
	else
		snprintf(str, sizeof(str),"%.4f", current_target_value_ch1);
	lv_label_set_text(ch1_target_value_label, str);


	// CHANNEL 2
	if (current_target_value_ch2 == 0.0)
		snprintf(str, sizeof(str), "%.1f", current_target_value_ch2);
	else
		snprintf(str, sizeof(str), "%.4f", current_target_value_ch2);
	lv_label_set_text(ch2_target_value_label, str);
}


/* UPDATE TARGET UNIT LABELS -----------------------------------------------------*/

static void update_ui_target_unit_labels(void)
{
	if (ch1_target_unit_label == NULL || ch2_target_unit_label == NULL)
		return;

	// CHANNEL 1
	switch (current_target_unit_ch1)
	{
		case UNIT__UL:   lv_label_set_text(ch1_target_unit_label, "uL");   break;
		case UNIT__ML:   lv_label_set_text(ch1_target_unit_label, "mL");   break;
		case UNIT__HOUR: lv_label_set_text(ch1_target_unit_label, "hour"); break;
		case UNIT__MIN:  lv_label_set_text(ch1_target_unit_label, "min");  break;
		case UNIT__SEC:  lv_label_set_text(ch1_target_unit_label, "sec");  break;
		default: break;
	}

	// CHANNEL 2
	switch (current_target_unit_ch2)
	{
		case UNIT__UL:   lv_label_set_text(ch2_target_unit_label, "uL");   break;
		case UNIT__ML:   lv_label_set_text(ch2_target_unit_label, "mL");   break;
		case UNIT__HOUR: lv_label_set_text(ch2_target_unit_label, "hour"); break;
		case UNIT__MIN:  lv_label_set_text(ch2_target_unit_label, "min");  break;
		case UNIT__SEC:  lv_label_set_text(ch2_target_unit_label, "sec");  break;
		default: break;
	}
}

