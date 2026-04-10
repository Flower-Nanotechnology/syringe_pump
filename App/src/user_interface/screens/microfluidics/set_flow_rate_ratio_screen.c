/*
 ******************************************************************************
 * @file           : set_flow_rate_ratio_screen.c
 * @brief          : Set FRR screen creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <microfluidics/set_flow_rate_ratio_screen.h>


/* Private includes ----------------------------------------------------------*/

#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Screens
#include <microfluidics/set_flow_rate_params_screen.h>      // back button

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
#include <enter_btn_flow_rate_ratio.h>

// Type definitions
#include <type_defines.h>


/* Private variables ---------------------------------------------------------*/

/* =========================================
 *    UI
 * ========================================= */

static lv_obj_t * screen;

// Titles
static title_panel_t page_header_title;

// Back button
static btn_t back_btn;
static back_btn_cb_ctx_t back_btn_cb_ctx = {
	.back_btn_cb_ptr = set_flow_rate_params_screen_load,
	.param = SETTING_OPTION__SET_SYRINGE_DIAMETER
};

// Enter button
static btn_t enter_btn;
static enter_btn_flow_rate_ratio_cb_ctx_t enter_btn_ctx;

// Keyboard
static char keyboard_result[10] = "1";
static lv_obj_t * value_bg, * value_label;
static lv_obj_t * btn_matrix_keyboard;
static const char * btnm_map[] = {"7", "8", "9", "\n",
								  "4", "5", "6", "\n",
                                  "1", "2", "3", "\n",
								  ".", "0", LV_SYMBOL_BACKSPACE, ""};

// Channel select drop-down
static lv_obj_t * channel_select_dropdown;
static const char channel_select_dp_options[] = "CH1\n"
										        "CH2";

// Current panel
static lv_obj_t * current_value_title_bg, * current_value_title_label,
                * current_value_bg,       * current_value_label ;



/* =========================================
 *    LOGIC
 * ========================================= */

// Keyboard
static bool wrong_value_alert = false;

// Selected partial ratio
static frr_t selected_frr = {
	.ch1 = 1,
	.ch2 = 1
};
static int * selected_frr_channel_ptr = NULL;
static channel_t selected_channel;



//* Private function prototypes -----------------------------------------------*/

extern frr_t current_frr;





/* Private function prototypes -----------------------------------------------*/

static void screen_create(void);

// Button matrix (numeric keyboard) handler
static void keyboard_event_handler(lv_event_t * e);

// Drop-down
static void channel_select_dropdown_event_handler(lv_event_t * e);

// UI Setters
static void update_ui_current_value_label(channel_t channel);





void set_flow_rate_ratio_screen_load(int selected_channel_option)
{
	// Update local variables - 'selected'
	selected_frr = current_frr;
	selected_frr_channel_ptr = &selected_frr.ch1;

	// CH1 Selected in drop-down
	lv_dropdown_set_selected(channel_select_dropdown, 0);

	snprintf(keyboard_result, sizeof(keyboard_result), "%d", selected_frr.ch1);
	lv_label_set_text(value_label, keyboard_result);

	char str[20];
	snprintf(str, sizeof(str), "%d:%d", selected_frr.ch1, selected_frr.ch2);
	lv_label_set_text(current_value_label, str);


	// Set enter button callback context
	enter_btn_ctx.current_flow_rate_ratio_ptr  = &current_frr;
	enter_btn_ctx.selected_flow_rate_ratio_ptr = &selected_frr;
	enter_btn_flow_rate_ratio_set_cb_ctx(&enter_btn, &enter_btn_ctx);


	// Load screen
	lv_screen_load(screen);
}


void set_flow_rate_ratio_screen_create(void)
{
	screen_create();
}





static void screen_create(void)
{
	screen = lv_obj_create(NULL);


	/* =========================================
	 *    PAGE HEADER
	 * ========================================= */

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);
	title_panel_set_text(&page_header_title, "FLOW RATE RATIO");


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
	 *    DROPDOWNS
	 * ========================================= */

	/* VOLUME UNIT DROPDOWN ------------------------------------------------------*/
	channel_select_dropdown = lv_dropdown_create(screen);
	lv_dropdown_set_options(channel_select_dropdown, channel_select_dp_options);
	lv_dropdown_set_dir(channel_select_dropdown, LV_DIR_BOTTOM);
	lv_dropdown_set_symbol(channel_select_dropdown, LV_SYMBOL_UP);
	lv_obj_set_size(channel_select_dropdown, 139, 35);
	lv_obj_set_pos(channel_select_dropdown, 10, 115);


	// Dropdown closed
	lv_obj_set_style_bg_color(channel_select_dropdown, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_bg_opa(channel_select_dropdown, LV_OPA_COVER, LV_PART_MAIN);
	lv_obj_set_style_text_color(channel_select_dropdown, lv_color_white(), LV_PART_MAIN);
	lv_obj_set_style_text_font(channel_select_dropdown, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	lv_obj_set_style_border_width(channel_select_dropdown, 0, LV_PART_MAIN);
	lv_obj_set_style_radius(channel_select_dropdown, 0, LV_PART_MAIN);
	lv_obj_add_event_cb(channel_select_dropdown, channel_select_dropdown_event_handler, LV_EVENT_ALL, NULL);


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
	lv_obj_center(value_label);


	/* =========================================
	 *    CURRENT VALUE PANEL
	 * ========================================= */

	/* CURRENT VALUE TITLE BACKGROUND --------------------------------------------*/
	current_value_title_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(current_value_title_bg);
	lv_obj_add_style(current_value_title_bg, &secondary_blue_bg_style, LV_PART_MAIN);
	lv_obj_set_size(current_value_title_bg, 139, 21);
	lv_obj_set_pos(current_value_title_bg, 10, 169);


	/* CURRENT VALUE TITLE LABEL -------------------------------------------------*/
	current_value_title_label = lv_label_create(current_value_title_bg);
	lv_obj_add_style(current_value_title_label, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(current_value_title_label, &lv_font_montserrat_semibold_14, LV_PART_MAIN);
	lv_label_set_text(current_value_title_label, "FRR - CH1:CH2");
	lv_obj_center(current_value_title_label);


	/* CURRENT VALUE BACKGROUND --------------------------------------------------*/
	current_value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(current_value_bg);
	lv_obj_add_style(current_value_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(current_value_bg, 139, 35);
	lv_obj_set_pos(current_value_bg, 10, 195);


	/* CURRENT VALUE LABEL -------------------------------------------------------*/
	current_value_label = lv_label_create(current_value_bg);
	lv_obj_add_style(current_value_label, &black_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(current_value_label, &lv_font_montserrat_semibold_20, LV_PART_MAIN);
	lv_obj_center(current_value_label);


	/* =========================================
	 *    PAGE HEADER (BUTTONS)
	 * ========================================= */

	// Back button
	back_btn_create(screen, &back_btn);
	back_btn_set_cb_ctx(&back_btn, &back_btn_cb_ctx);

	// Enter button
	enter_btn_flow_rate_ratio_create(screen, &enter_btn);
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
				*selected_frr_channel_ptr = 0;
				return;
			}
    	}
    	else
    	{
    		// Handle decimal point
			if (strcmp(txt, ".") == 0)
			{
				return;
			}
			else
			{
				// Non-int treatment
				if (!isdigit((unsigned char)txt[0]))
					return;

				if (strcmp(keyboard_result, "0") == 0 || strcmp(keyboard_result, "0.0") == 0)
				{
					strcpy(keyboard_result, txt);
				}
				else
				{
					// Avoid overflow
					if (len < sizeof(keyboard_result) - 1)
					{
						if (strcmp(keyboard_result, "0") == 0)
						{
							keyboard_result[0] = txt[0];
							keyboard_result[1] = '\0';
						}
						else
						{
							strncat(keyboard_result, txt, 1);
						}
					}
				}
			}
    	}

		// Convert text to double
		char *endptr;

		errno = 0;
		long value = strtol(keyboard_result, &endptr, 10);

		if (endptr == keyboard_result || errno == ERANGE)
		{
			wrong_value_alert = true;
			return;
		}
		else
		{
			// Save partial ratio value
			*selected_frr_channel_ptr = (int)value;

			// Update UI
			lv_label_set_text(value_label, keyboard_result);  // keyboard view box
	        update_ui_current_value_label(selected_channel);  // current frr view box
		}
    }
}



/* DROPDOWN ----------------------------------------------------------------------*/

// CHANNEL SELECT DROPDOWN EVENT HANDLER
static void channel_select_dropdown_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target_obj(e);

    if(code == LV_EVENT_READY)   // dropdown opened
	{
		lv_obj_t * list = lv_dropdown_get_list(channel_select_dropdown);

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
        // CH1
        case 0:
        	selected_frr_channel_ptr = &selected_frr.ch1;
        	selected_channel = CHANNEL__CH1;
        	snprintf(keyboard_result, sizeof(keyboard_result), "%d", selected_frr.ch1);
			break;

        // CH2
        case 1:
        	selected_frr_channel_ptr = &selected_frr.ch2;
        	selected_channel = CHANNEL__CH2;
        	snprintf(keyboard_result, sizeof(keyboard_result), "%d", selected_frr.ch2);
			break;
        }

        // Update UI
        lv_label_set_text(value_label, keyboard_result);
        update_ui_current_value_label(selected_channel);
    }
}





/* =========================================
 *    UI SETTERS
 * ========================================= */


static void update_ui_current_value_label(channel_t channel)
{
	if (value_label == NULL)
		return;

	char str[20];

	switch (channel)
	{
	// CHANNEL 1
	case CHANNEL__CH1:
		snprintf(str, sizeof(str), "%d:%d", *selected_frr_channel_ptr, selected_frr.ch2);
		break;

	// CHANNEL 2
	case CHANNEL__CH2:
		snprintf(str, sizeof(str), "%d:%d", selected_frr.ch1, *selected_frr_channel_ptr);
		break;


	case CHANNEL__NO_CHANNEL:
		break;
	case CHANNEL__MICROFLUIDICS:
		break;
	}

	lv_label_set_text(current_value_label, str);
}
