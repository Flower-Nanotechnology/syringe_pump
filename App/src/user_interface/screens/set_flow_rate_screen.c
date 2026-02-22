/*
 ******************************************************************************
 * @file           : set_flow_rate_screen.c
 * @brief          : Set flow rate screen creation, stylization and
 * 					 load functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "set_flow_rate_screen.h"

#include <string.h>
#include <stdio.h>

// Screens
#include "select_channel_screen.h"

// Styles
#include "colors.h"
#include "text_styles.h"
#include "solid_color_bg_styles.h"

// Fonts
#include "fonts_config.h"

// Panels
#include "title_panel.h"

// Buttons
#include "back_btn.h"

// Type definitions
#include "type_definitions.h"


/* Private variables ---------------------------------------------------------*/
static lv_obj_t * screen;

// Header panel
static title_panel_t page_header_title;
static title_panel_t page_header_subtitle;

static lv_obj_t * enter_btn, * enter_btn_label;

// Keyboard
lv_obj_t * btn_matrix_keyboard;

static const char * btnm_map[] = {"7", "8", "9", "\n",
								  "4", "5", "6", "\n",
                                  "1", "2", "3", "\n",
								  ".", "0", LV_SYMBOL_BACKSPACE, ""};

lv_obj_t * value_bg, * value_label;
static char result[10] = "0.0";


static void event_handler(lv_event_t * e);



void set_flow_rate_screen_create(void)
{
	screen = lv_obj_create(NULL);


	/* =========================================
	 *    PAGE HEADER
	 * ========================================= */

	// Back button
	back_btn_create(screen, select_channel_screen_load, SETTING_OPTION__SET_FLOW_RATE);

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);
	title_panel_set_text(&page_header_title, "FLOW RATE");

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);



	/* ENTER BUTTON BACKGROUND ---------------------------------------------------*/
	enter_btn = lv_button_create(screen);
	lv_obj_add_style(enter_btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(enter_btn, 49, 45);
	lv_obj_set_pos(enter_btn, 69, 10);
	//lv_obj_add_event_cb(settings_btn, settings_btn_event_cb, LV_EVENT_CLICKED, NULL);


	/* SETTING BUTTON ICON BACKGROUND --------------------------------------------*/
	enter_btn_label = lv_label_create(enter_btn);
    lv_obj_remove_style_all(enter_btn_label);
    lv_obj_add_style(enter_btn_label, &white_text_style, LV_PART_MAIN);
    lv_obj_set_style_text_font(enter_btn_label, &lv_font_montserrat_12, LV_PART_MAIN);
	lv_label_set_text(enter_btn_label, LV_SYMBOL_OK);
    lv_obj_center(enter_btn_label);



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
	lv_obj_add_style(btn_matrix_keyboard, &secondary_blue_bg_style, LV_PART_ITEMS);
	lv_obj_add_style(btn_matrix_keyboard, &white_text_style, LV_PART_ITEMS);
	lv_obj_set_style_text_font(btn_matrix_keyboard, &lv_font_montserrat_semibold_24, LV_PART_ITEMS);

	// Buttons while being pressed
	lv_obj_add_style(btn_matrix_keyboard, &primary_grey_bg_style, LV_PART_ITEMS | LV_STATE_PRESSED);
	lv_obj_add_style(btn_matrix_keyboard, &black_text_style, LV_PART_ITEMS | LV_STATE_PRESSED);

	lv_obj_set_size(btn_matrix_keyboard, 151, 155);
	lv_obj_set_pos(btn_matrix_keyboard, 159, 75);

	lv_obj_add_event_cb(btn_matrix_keyboard, event_handler, LV_EVENT_ALL, NULL);

	// Vizualization panel
	value_bg = lv_obj_create(screen);
	lv_obj_remove_style_all(value_bg);
	lv_obj_add_style(value_bg, &secondary_grey_bg_style, LV_PART_MAIN);

	lv_obj_set_style_border_width(value_bg, 3, LV_PART_MAIN);
	lv_obj_set_style_border_color(value_bg, lv_color_hex(PRIMARY_BLUE), LV_PART_MAIN);
	lv_obj_set_style_border_opa(value_bg, LV_OPA_COVER, LV_PART_MAIN);

	lv_obj_set_size(value_bg, 139, 35);
	lv_obj_set_pos(value_bg, 10, 75);

	value_label = lv_label_create(value_bg);
	lv_obj_set_style_text_font(value_label, &lv_font_montserrat_semibold_20, LV_PART_MAIN);
	lv_label_set_text(value_label, result);
	lv_obj_center(value_label);
}



static void event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target_obj(e);

    if(code == LV_EVENT_VALUE_CHANGED)
    {
    	uint32_t id = lv_buttonmatrix_get_selected_button(obj);
		size_t len = strlen(result);

    	if (id == 11)
    	{
    		if (len > 0)
    			result[len - 1] = '\0';
    	}
    	else
    	{
			const char * txt = lv_buttonmatrix_get_button_text(obj, id);

			// If txt == "."
			if (strcmp(txt, ".") == 0)
			{
				// If already has "." ignores it
				if (strchr(result, '.') != NULL)
					return;

				if (len == 0)  // If empty -> "0."
					strcpy(result, "0.");
				else
					strncat(result, ".", sizeof(result) - len - 1);
			}
			else
			{
				// Regular number
				strncat(result, txt, sizeof(result) - len - 1);
			}
    	}
        lv_label_set_text(value_label, result);
    }
}


void set_flow_rate_screen_load(int selected_channel_option)
{
	if(selected_channel_option == CHANNEL__CH1)
	{
		title_panel_set_text(&page_header_subtitle, "CHANNEL 1");
	} else
	if (selected_channel_option == CHANNEL__CH2)
	{
		title_panel_set_text(&page_header_subtitle, "CHANNEL 2");
	}

	lv_screen_load(screen);
}

