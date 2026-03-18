/*
 ******************************************************************************
 * @file           : set_syringe_diameter_screen.c
 * @brief          : Set unit screen creation, stylization and load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <general/set_syringe_diameter_screen.h>


/* Private includes ----------------------------------------------------------*/

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Screens
#include <general/select_channel_screen.h>            // back button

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
#include <enter_btn_syringe_diameter.h>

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
static back_btn_cb_ctx_t back_btn_cb_ctx = {
	.back_btn_cb_ptr = select_channel_screen_load,
	.param = SETTING_OPTION__SET_SYRINGE_DIAMETER
};

// Enter button
static btn_t enter_btn;
static enter_btn_syringe_diameter_cb_ctx_t enter_btn_ctx;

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

// Current panel
static lv_obj_t * current_value_title_bg, * current_value_title_label,
                * current_value_bg,       * current_value_label ;



/* =========================================
 *    LOGIC
 * ========================================= */

// Keyboard
static uint8_t current_decimals = 1;
static bool wrong_value_alert = false;

// Current syringe diameter pointer
static double   * current_syringe_diameter_value_ptr = NULL;

// Selected syringe diameter
static double selected_syringe_diameter_value = 0.0;



//* Private function prototypes -----------------------------------------------*/

extern double current_syringe_diameter_ch1;
extern double current_syringe_diameter_ch2;





/* Private function prototypes -----------------------------------------------*/

static void screen_create(void);

// Button matrix (numeric keyboard) handler
static void keyboard_event_handler(lv_event_t * e);

// UI Setters
static void update_ui_post_saved(void);





void set_syringe_diameter_screen_load(int selected_channel_option)
{
	switch ((channel_t)selected_channel_option)
	{
	// CHANNEL 1
	case CHANNEL__CH1:

		title_panel_set_text(&page_header_subtitle, "CHANNEL 1");

		// Update local variables - 'selected'
		selected_syringe_diameter_value = current_syringe_diameter_ch1;

		// Update reference to current vabiables
		current_syringe_diameter_value_ptr = &current_syringe_diameter_ch1;

		break;


	// CHANNEL 2
	case CHANNEL__CH2:

		title_panel_set_text(&page_header_subtitle, "CHANNEL 2");

		// Update local variables - 'selected'
		selected_syringe_diameter_value = current_syringe_diameter_ch2;

		// Update reference to current vabiables
		current_syringe_diameter_value_ptr = &current_syringe_diameter_ch2;

		break;


	case CHANNEL__NO_CHANNEL:
		break;

	case CHANNEL__MICROFLUIDICS:
		break;
	}


	// Set enter button callback context
	enter_btn_ctx.current_syringe_diameter_value_ptr  = current_syringe_diameter_value_ptr;
	enter_btn_ctx.selected_syringe_diameter_value_ptr = &selected_syringe_diameter_value;
	enter_btn_ctx.update_ui_cb = update_ui_post_saved;
	enter_btn_syringe_diameter_set_cb_ctx(&enter_btn, &enter_btn_ctx);


	// Display current value on keyboard view panel
	update_ui_post_saved();

	// Load screen
	lv_screen_load(screen);
}


void set_syringe_diameter_screen_create(void)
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
	title_panel_set_text(&page_header_title, "SYRINGE DIAMETER");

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
	lv_obj_center(value_label);


	/* CURRENT VALUE TITLE BACKGROUND --------------------------------------------*/
	unit_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(unit_bg);
	lv_obj_add_style(unit_bg, &secondary_grey_bg_style, LV_PART_MAIN);
	lv_obj_set_size(unit_bg, 139, 35);
	lv_obj_set_pos(unit_bg, 10, 115);


	/* CURRENT VALUE TITLE LABEL -------------------------------------------------*/
	unit_label = lv_label_create(unit_bg);
	lv_obj_add_style(unit_label, &black_text_style, LV_PART_MAIN);
	lv_label_set_text(unit_label, "UNIT: mm");
	lv_obj_set_style_text_font(unit_label, &lv_font_montserrat_semibold_20, LV_PART_MAIN);
	lv_obj_center(unit_label);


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
	lv_label_set_text(current_value_title_label, "CURRENT VALUE");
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
	enter_btn_syringe_diameter_create(screen, &enter_btn);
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
				selected_syringe_diameter_value = 0.0;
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

						if(decimals >= 2)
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
			selected_syringe_diameter_value = value;

			// Update text in UI
			lv_label_set_text(value_label, keyboard_result);
		}
    }
}



/* =========================================
 *    UI SETTERS
 * ========================================= */


static void update_ui_post_saved(void)
{
	// Update flow rate view box
	char str[10];

	// Update keyboard box
	snprintf(str, sizeof(str), "%.2f", selected_syringe_diameter_value);
	strncpy(keyboard_result, str, sizeof(keyboard_result) - 1);
	keyboard_result[sizeof(keyboard_result) - 1] = '\0';
	lv_label_set_text(value_label, keyboard_result);

	// Update current value box
	snprintf(str, sizeof(str), "%.2f", *current_syringe_diameter_value_ptr);
	lv_label_set_text(current_value_label, str);
}
