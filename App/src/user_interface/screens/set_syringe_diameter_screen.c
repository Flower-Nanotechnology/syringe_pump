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


/* Private includes ----------------------------------------------------------*/
#include "set_syringe_diameter_screen.h"

// Screens
#include "select_channel_screen.h"

// Styles
#include "styles.h"

// Panels
#include "title_panel.h"

// Buttons
#include "back_btn.h"

// Type definitions
#include "type_defines.h"


/* Private variables ---------------------------------------------------------*/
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



//* Private function prototypes -----------------------------------------------*/





void set_syringe_diameter_screen_create(void)
{
	screen = lv_obj_create(NULL);


	/* =========================================
	 *    PAGE HEADER
	 * ========================================= */

	// Title
	title_panel_create(&page_header_title, screen, TYPOGRAPHY__TITLE);
	title_panel_set_text(&page_header_title, "SYRING DIAMETER");

	// Subtitle
	title_panel_create(&page_header_subtitle, screen, TYPOGRAPHY__SUBTITLE);


	/* =========================================
	 *    PAGE HEADER (BUTTONS)
	 * ========================================= */

	// Back button
	back_btn_create(screen, &back_btn, &back_btn_cb_ctx);
}


void set_syringe_diameter_screen_load(int selected_channel_option)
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

