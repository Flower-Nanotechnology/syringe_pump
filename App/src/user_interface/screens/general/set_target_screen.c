/*
 ******************************************************************************
 * @file           : set_target_screen.c
 * @brief          : Set target screen creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <general/set_target_screen.h>


/* Private includes ----------------------------------------------------------*/

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Screens
#include <general/select_channel_screen.h>
#include <general/settings_screen.h>

// Styles
#include <colors.h>
#include <text_styles.h>
#include <solid_color_bg_styles.h>

// Fonts
#include <fonts_config.h>

// Panels
#include <title_panel.h>

// Buttons
#include <back_btn.h>
#include <enter_btn_target.h>

// Type definitions
#include <type_defines.h>


/* Private variables ---------------------------------------------------------*/

/* =========================================
 *    UI
 * ========================================= */

static lv_obj_t * screen;

// Titles
static title_panel_t page_header_title;
static title_panel_t page_header_subtitle;

// Back button
static btn_t back_btn;
static back_btn_cb_ctx_t back_btn_cb_ctx;

// Enter button
static btn_t enter_btn;
static enter_btn_target_cb_ctx_t enter_btn_ctx;

// Keyboard
static char keyboard_result[10] = "0.0";
static lv_obj_t * value_bg, * value_label;
static lv_obj_t * btn_matrix_keyboard;
static const char * btnm_map[] = {"7", "8", "9", "\n",
								  "4", "5", "6", "\n",
                                  "1", "2", "3", "\n",
								  ".", "0", LV_SYMBOL_BACKSPACE, ""};

// Unit panel
static lv_obj_t * unit_bg, * unit_label;

// Target type dropdown
static lv_obj_t * target_type_dropdown;
static const char target_type_dp_options[] = "Volume\n"
										     "Time";

// Target type unit dropdown
static lv_obj_t * target_unit_dropdown;


static char vol_unit_dp_options[] =  "uL\n"
									 "mL";

static char time_unit_dp_options[] = "sec\n"
								     "min\n"
								     "hour";

static char * current_target_unit_dp_options = vol_unit_dp_options;


/* =========================================
 *    LOGIC
 * ========================================= */

// Keyboard
static uint8_t current_decimals = 1;
static bool wrong_value_alert = false;

// Current target info
static double   * current_target_value_ptr = NULL;
static target_t * current_target_type_ptr  = NULL;
static unit_t   * current_target_unit_ptr  = NULL;

static motor_params_t * current_motor_params_ptr = NULL;

// Selected flow info
static double   selected_target_value  =   0.0;
static target_t selected_target_type   =   TARGET__VOLUME;
static unit_t   selected_target_unit   =   UNIT__ML;


/* Exported variables --------------------------------------------------------*/

// CHANNEL 1
extern target_t current_target_type_ch1;     // TARGET TYPE     = VOLUME
extern double   current_target_value_ch1;    // TARGET VALUE    = 0.0
extern unit_t   current_target_unit_ch1;     // TARGET UNIT     = mL/min

// CHANNEL 2
extern target_t current_target_type_ch2;      // TARGET TYPE     = VOLUME
extern double   current_target_value_ch2;     // TARGET VALUE    = 0.0
extern unit_t   current_target_unit_ch2;      // TARGET UNIT     = mL/min

// MICROFLUIDICS
extern target_t current_target_type_uf;       // TARGET TYPE     = VOLUME
extern double   current_target_value_uf;      // TARGET VALUE    = 0.0
extern unit_t   current_target_unit_uf;       // TARGET UNIT     = mL/min

// MOTOR PARAMS STRUCT
extern motor_params_t ch1_params;
extern motor_params_t ch2_params;
extern motor_params_t uf_params;




/* Private function prototypes -----------------------------------------------*/

static void screen_create(void);

// Button matrix (numeric keyboard) handler
static void keyboard_event_handler(lv_event_t * e);

// Drop-drown handler
static void target_type_dropdown_event_handler(lv_event_t * e);
static void target_unit_dropdown_event_handler(lv_event_t * e);

// UI Setters
static void update_ui_unit_label(void);
static void update_ui_post_saved(void);





/* Exported functions --------------------------------------------------------*/

void set_target_screen_create(void)
{
	screen_create();
}


void set_target_screen_load(int selected_channel_option)
{
	switch ((channel_t)selected_channel_option)
	{
	// MODE = INJECTION | SELECTED CHANNEL = CH1
	case CHANNEL__CH1:

		title_panel_set_text(&page_header_subtitle, "CHANNEL 1");

		// Update local variables - 'selected'
		selected_target_value = current_target_value_ch1;
		selected_target_type  = current_target_type_ch1;
		selected_target_unit  = current_target_unit_ch1;

		// Update reference to current vabiables
		current_target_value_ptr = &current_target_value_ch1;
		current_target_type_ptr  = &current_target_type_ch1;
		current_target_unit_ptr  = &current_target_unit_ch1;
		current_motor_params_ptr = &ch1_params;

		// Set back button context
		back_btn_cb_ctx.back_btn_cb_ptr = select_channel_screen_load;
		back_btn_cb_ctx.param = SETTING_OPTION__SET_TARGET;

		break;

	// MODE = INJECTION | SELECTED CHANNEL = CH2
	case CHANNEL__CH2:

		title_panel_set_text(&page_header_subtitle, "CHANNEL 2");

		// Update local variables - 'selected'
		selected_target_type  = current_target_type_ch2;
		selected_target_value = current_target_value_ch2;
		selected_target_unit  = current_target_unit_ch2;

		// Update reference to current vabiables
		current_target_type_ptr  = &current_target_type_ch2;
		current_target_value_ptr = &current_target_value_ch2;
		current_target_unit_ptr  = &current_target_unit_ch2;
		current_motor_params_ptr = &ch2_params;

		// Set back button context
		back_btn_cb_ctx.back_btn_cb_ptr = select_channel_screen_load;
		back_btn_cb_ctx.param = SETTING_OPTION__SET_TARGET;

		break;

	// MODE = MICROFLUIDICS
	case CHANNEL__MICROFLUIDICS:

		title_panel_set_text(&page_header_subtitle, "MICROFLUIDICS");

		// Update local variables - 'selected'
		selected_target_type  = current_target_type_uf;
		selected_target_value = current_target_value_uf;
		selected_target_unit  = current_target_unit_uf;

		// Update reference to current vabiables
		current_target_type_ptr  = &current_target_type_uf;
		current_target_value_ptr = &current_target_value_uf;
		current_target_unit_ptr  = &current_target_unit_uf;
		current_motor_params_ptr = &uf_params;

		// Set back button context
		back_btn_cb_ctx.back_btn_cb_ptr = settings_screen_load;
		back_btn_cb_ctx.param = SETTING_OPTION__NO_OPTION;

		break;


	case CHANNEL__NO_CHANNEL:
		break;
	}

	// Set back button callback context
	back_btn_set_cb_ctx(&back_btn, &back_btn_cb_ctx);

	// Update flow rate view box
	char str[10];

	if (selected_target_value == 0.0)
	    snprintf(str, sizeof(str), "%.1f", selected_target_value);
	else
	    snprintf(str, sizeof(str), "%.4f", selected_target_value);

	strncpy(keyboard_result, str, sizeof(keyboard_result) - 1);
	keyboard_result[sizeof(keyboard_result) - 1] = '\0';

	lv_label_set_text(value_label, keyboard_result);

	// Update unit view box
	update_ui_unit_label();

	// Set enter button callback context
	enter_btn_ctx.current_target_type_ptr  = current_target_type_ptr;
	enter_btn_ctx.current_target_value_ptr  = current_target_value_ptr;
	enter_btn_ctx.current_target_unit_ptr = current_target_unit_ptr;
	enter_btn_ctx.current_motor_params_ptr = current_motor_params_ptr;
	enter_btn_ctx.selected_target_type_ptr  = &selected_target_type;
	enter_btn_ctx.selected_target_value_ptr  = &selected_target_value;
	enter_btn_ctx.selected_target_unit_ptr = &selected_target_unit;
	enter_btn_ctx.update_ui_cb = update_ui_post_saved;
	enter_btn_target_set_cb_ctx(&enter_btn, &enter_btn_ctx);


	// Load screen
	lv_screen_load(screen);
}





/* Creation function ---------------------------------------------------------*/

static void screen_create(void)
{
	screen = lv_obj_create(NULL);


	/* =========================================
	 *    PAGE HEADER (TITLE)
	 * ========================================= */

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);
	title_panel_set_text(&page_header_title, "TARGET");

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);


	/* =========================================
	 *    KEYBOARD
	 * ========================================= */

	btn_matrix_keyboard = lv_buttonmatrix_create(screen);
	lv_buttonmatrix_set_map(btn_matrix_keyboard, btnm_map);

	// Button matrix background
	lv_obj_add_style(btn_matrix_keyboard, &transp_bg_style, LV_PART_MAIN);
	lv_obj_set_style_pad_row(btn_matrix_keyboard, 5, LV_PART_MAIN);
	lv_obj_set_style_pad_column(btn_matrix_keyboard, 5, LV_PART_MAIN);

	// Buttons
	lv_obj_add_style(btn_matrix_keyboard, &primary_blue_bg_style, LV_PART_ITEMS);
	lv_obj_add_style(btn_matrix_keyboard, &white_text_style, LV_PART_ITEMS);
	lv_obj_set_style_text_font(btn_matrix_keyboard, &lv_font_montserrat_semibold_24, LV_PART_ITEMS);

	// Buttons while being pressed
	lv_obj_add_style(btn_matrix_keyboard, &primary_grey_bg_style, LV_PART_ITEMS | LV_STATE_PRESSED);
	lv_obj_add_style(btn_matrix_keyboard, &black_text_style, LV_PART_ITEMS | LV_STATE_PRESSED);

	lv_obj_set_size(btn_matrix_keyboard, 151, 155);
	lv_obj_set_pos(btn_matrix_keyboard, 159, 75);

	lv_obj_add_event_cb(btn_matrix_keyboard, keyboard_event_handler, LV_EVENT_VALUE_CHANGED, NULL);


	/* =========================================
	 *    VIZUALIZATION PANEL
	 * ========================================= */


	/* TARGET BACKGROUND ---------------------------------------------------------*/
	value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(value_bg);
	lv_obj_add_style(value_bg, &secondary_grey_bg_style, LV_PART_MAIN);

	lv_obj_set_style_border_width(value_bg, 3, LV_PART_MAIN);
	lv_obj_set_style_border_color(value_bg, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_border_opa(value_bg, LV_OPA_COVER, LV_PART_MAIN);

	lv_obj_set_size(value_bg, 139, 35);
	lv_obj_set_pos(value_bg, 10, 75);


	/* TARGET LABEL --------------------------------------------------------------*/
	value_label = lv_label_create(value_bg);
	lv_obj_set_style_text_font(value_label, &lv_font_montserrat_semibold_20, LV_PART_MAIN);
	lv_label_set_text(value_label, keyboard_result);
	lv_obj_center(value_label);


	/* UNIT BACKGROUND -----------------------------------------------------------*/
	unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(unit_bg);
	lv_obj_add_style(unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);

	lv_obj_set_size(unit_bg, 139, 35);
	lv_obj_set_pos(unit_bg, 10, 115);


	/* UNIT LABEL ----------------------------------------------------------------*/
	unit_label = lv_label_create(unit_bg);
	lv_obj_set_style_text_font(unit_label, &lv_font_montserrat_semibold_20, LV_PART_MAIN);
	lv_label_set_text(unit_label, "mL");
	lv_obj_center(unit_label);


	/* =========================================
	 *    DROPDOWNS
	 * ========================================= */

	/* TARGET TYPE DROPDOWN ------------------------------------------------------*/
	target_type_dropdown = lv_dropdown_create(screen);
	lv_dropdown_set_options(target_type_dropdown, target_type_dp_options);
	lv_dropdown_set_selected(target_type_dropdown, 0);
	lv_dropdown_set_dir(target_type_dropdown, LV_DIR_BOTTOM);
	lv_dropdown_set_symbol(target_type_dropdown, LV_SYMBOL_UP);
	lv_obj_set_size(target_type_dropdown, 139, 35);
	lv_obj_set_pos(target_type_dropdown, 10, 155);


	// Dropdown closed
	lv_obj_set_style_bg_color(target_type_dropdown, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_bg_opa(target_type_dropdown, LV_OPA_COVER, LV_PART_MAIN);
	lv_obj_set_style_text_color(target_type_dropdown, lv_color_white(), LV_PART_MAIN);
	lv_obj_set_style_text_font(target_type_dropdown, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_set_style_border_width(target_type_dropdown, 0, LV_PART_MAIN);
	lv_obj_set_style_radius(target_type_dropdown, 0, LV_PART_MAIN);
	lv_obj_add_event_cb(target_type_dropdown, target_type_dropdown_event_handler, LV_EVENT_ALL, NULL);


	/* TARGET TYPE UNIT DROPDOWN -------------------------------------------------*/
	target_unit_dropdown = lv_dropdown_create(screen);
	lv_dropdown_set_options(target_unit_dropdown, current_target_unit_dp_options);
	lv_dropdown_set_selected(target_unit_dropdown, 1);
	lv_dropdown_set_dir(target_unit_dropdown, LV_DIR_BOTTOM);
	lv_dropdown_set_symbol(target_unit_dropdown, LV_SYMBOL_UP);
	lv_obj_set_size(target_unit_dropdown, 139, 35);
	lv_obj_set_pos(target_unit_dropdown, 10, 195);


	// Dropdown closed
	lv_obj_set_style_bg_color(target_unit_dropdown, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_bg_opa(target_unit_dropdown, LV_OPA_COVER, LV_PART_MAIN);
	lv_obj_set_style_text_color(target_unit_dropdown, lv_color_white(), LV_PART_MAIN);
	lv_obj_set_style_text_font(target_unit_dropdown, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_set_style_border_width(target_unit_dropdown, 0, LV_PART_MAIN);
	lv_obj_set_style_radius(target_unit_dropdown, 0, LV_PART_MAIN);
	lv_obj_add_event_cb(target_unit_dropdown, target_unit_dropdown_event_handler, LV_EVENT_ALL, NULL);


	/* =========================================
	 *    PAGE HEADER (BUTTONS)
	 * ========================================= */

	// Back button
	back_btn_create(screen, &back_btn);

	// Enter button
	enter_btn_target_create(screen, &enter_btn);
}



/* =========================================
 *    EVENT CALLBACK FUNCTIONS
 * ========================================= */


/* KEYBOARD - BUTTON MATRIX ------------------------------------------------------*/

static void keyboard_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    // Button infos
    lv_obj_t * obj = lv_event_get_target_obj(e);
	uint32_t id = lv_buttonmatrix_get_selected_button(obj);
	const char * txt = lv_buttonmatrix_get_button_text(obj, id);

    if(code == LV_EVENT_VALUE_CHANGED)
    {
		size_t len = strlen(keyboard_result);

		if (strcmp(txt, LV_SYMBOL_BACKSPACE) == 0)
    	{
    		if (len > 0)
    			keyboard_result[len - 1] = '\0';

    		if (keyboard_result[0] == '\0')
			{
				lv_label_set_text(value_label, "");
				selected_target_value = 0.0;
				return;
			}
    	}
    	else
    	{
    		// Handle decimal point
			if (strcmp(txt, ".") == 0)
			{
				// If already has "." ignores it
				if (strchr(keyboard_result, '.') != NULL)
					return;

				if (len == 0)  // If empty -> "0."
					strcpy(keyboard_result, "0.");
				else
					strncat(keyboard_result, ".", sizeof(keyboard_result) - len - 1);
			}
			else
			{
				if (strcmp(keyboard_result, "0") == 0 || strcmp(keyboard_result, "0.0") == 0)
				{
					strcpy(keyboard_result, txt);
				}
				else
				{
					// decimal verification
					char * dot = strchr(keyboard_result, '.');

					if(dot != NULL)
					{
						size_t decimals = strlen(dot + 1);

						if(decimals >= 4)
							return;
					}

					// Regular number
					strncat(keyboard_result, txt, sizeof(keyboard_result) - len - 1);
				}
			}
    	}

		// Update decimals
		char *dot = strchr(keyboard_result, '.');
		if(dot)
		    current_decimals = strlen(dot + 1);
		else
		    current_decimals = 0;

		// Convert text to double
		char *endptr;

		errno = 0;
		double value = strtod(keyboard_result, &endptr);

		if (endptr == keyboard_result || errno == ERANGE)
		{
			wrong_value_alert = true;
			return;
		}
		else
		{
			// Save the target value
			selected_target_value = value;

			// Update text in UI
			lv_label_set_text(value_label, keyboard_result);
		}
    }
}



/* DROPDOWN ----------------------------------------------------------------------*/

// VOLUME UNIT DROPDOWN EVENT HANDLER
static void target_type_dropdown_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target_obj(e);

    if(code == LV_EVENT_READY)   // dropdown opened
	{
		lv_obj_t * list = lv_dropdown_get_list(target_type_dropdown);

		if(list)
		{
			// Whole opened widget
			lv_obj_set_style_bg_color(list, lv_color_hex(SECONDARY_BLUE), LV_PART_MAIN);
			lv_obj_set_style_text_color(list, lv_color_white(), LV_PART_MAIN);
			lv_obj_set_style_text_font(list, &lv_font_montserrat_semibold_14, LV_PART_MAIN);
			lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
			lv_obj_set_style_radius(list, 0, LV_PART_MAIN);
			lv_obj_set_y(list, lv_obj_get_y(list) + 10);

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
        // Selected target type = VOLUME
        case 0:
			current_target_unit_dp_options = vol_unit_dp_options;
			selected_target_type = TARGET__VOLUME;
			selected_target_unit = UNIT__ML;
			break;

		// Selected target type = TIME
        case 1:
        	current_target_unit_dp_options = time_unit_dp_options;
        	selected_target_type = TARGET__TIME;
        	selected_target_unit = UNIT__MIN;
			break;
        }

        // Update UI
		lv_dropdown_set_options(target_unit_dropdown, current_target_unit_dp_options);
		lv_dropdown_set_selected(target_unit_dropdown, 1);
        update_ui_unit_label();
    }
}


// TIME UNIT DROPDOWN EVENT HANDLER
static void target_unit_dropdown_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target_obj(e);

    if(code == LV_EVENT_READY)   // dropdown opened
	{
		lv_obj_t * list = lv_dropdown_get_list(target_unit_dropdown);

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

        // Update unit view box
		switch (selected_target_type)
		{
		// Selected target type = VOLUME
		case TARGET__VOLUME:
			switch (sel)
			{
				case 0: selected_target_unit = UNIT__UL; break; // uL
				case 1: selected_target_unit = UNIT__ML; break; // mL
				default: break;
			}
			break;

		// Selected target type = TIME
		case TARGET__TIME:
			switch (sel)
			{
			case 0: selected_target_unit = UNIT__SEC;  break; // sec
			case 1: selected_target_unit = UNIT__MIN;  break; // min
			case 2: selected_target_unit = UNIT__HOUR; break; // hour
			default: break;
			}
			break;
		}

        // Update UI
        update_ui_unit_label();
    }
}



/* =========================================
 *    UI SETTERS
 * ========================================= */


/* UPDATE UI UNIT LABEL ----------------------------------------------------------*/

static void update_ui_unit_label(void)
{
	if (unit_label == NULL)
		return;

	// Update unit view box
	switch (selected_target_type)
	{
		// Selected target type = VOLUME
		case TARGET__VOLUME:
		{
			lv_dropdown_set_selected(target_type_dropdown, 0);

			switch (selected_target_unit)
			{
				case UNIT__UL:
				{
					lv_dropdown_set_selected(target_unit_dropdown, 0);
					lv_label_set_text(unit_label, "uL");
					break;
				}
				case UNIT__ML:
				{
					lv_dropdown_set_selected(target_unit_dropdown, 1);
					lv_label_set_text(unit_label, "mL");
					break;

				}
				default: break;
			}
			break;
		}

		// Selected target type = TIME
		case TARGET__TIME:
		{
			lv_dropdown_set_selected(target_type_dropdown, 1);

			switch (selected_target_unit)
			{
				case UNIT__SEC:
				{
					lv_dropdown_set_selected(target_unit_dropdown, 0);
					lv_label_set_text(unit_label, "sec");
					break;
				}

				case UNIT__MIN:
				{
					lv_dropdown_set_selected(target_unit_dropdown, 1);
					lv_label_set_text(unit_label, "min");
					break;
				}

				case UNIT__HOUR:
				{
					lv_dropdown_set_selected(target_unit_dropdown, 2);
					lv_label_set_text(unit_label, "hour");
					break;
				}

				default:
					break;
			}
			break;
		}

		default:
			break;
	}
}


static void update_ui_post_saved(void)
{
	// Update flow rate view box
	char str[10];

	if (selected_target_value == 0.0)
	{
	    snprintf(str, sizeof(str), "%.1f", selected_target_value);
	}
	else
	{
	    snprintf(str, sizeof(str), "%.4f", selected_target_value);
	}

	strncpy(keyboard_result, str, sizeof(keyboard_result) - 1);
	keyboard_result[sizeof(keyboard_result) - 1] = '\0';

	lv_label_set_text(value_label, keyboard_result);
}

