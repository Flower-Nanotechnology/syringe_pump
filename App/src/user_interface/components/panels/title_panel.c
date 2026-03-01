/*
 ******************************************************************************
 * @file           : title_panel.c
 * @brief          : Title panel create function with stylization
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <title_panel.h>


/* Private includes ----------------------------------------------------------*/

// Styles
#include <text_styles.h>
#include <fonts_config.h>


/* Function implementation ---------------------------------------------------*/

void title_panel_create(title_panel_t * panel, lv_obj_t * parent, int typography)
{
	/* =========================================
	 *    PAGE TITLE
	 * ========================================= */

	/* PAGE TITLE BACKGROUND -----------------------------------------------------*/
	panel->bg = lv_obj_create(parent);

	lv_obj_remove_style_all(panel->bg);

	if (typography == TYPOGRAPHY__TITLE)
	{
		lv_obj_set_size(panel->bg, 241, 23);
		lv_obj_set_pos(panel->bg, 69, 10);
	} else
	if (typography == TYPOGRAPHY__SUBTITLE)
	{
		lv_obj_set_size(panel->bg, 241, 22);
		lv_obj_set_pos(panel->bg, 69, 33);
	}


	/* PAGE TITLE LABEL ----------------------------------------------------------*/
	panel->label = lv_label_create(panel->bg);
	lv_obj_remove_style_all(panel->label);

	if (typography == TYPOGRAPHY__TITLE)
	{
		lv_obj_add_style(panel->label, &black_text_style, LV_PART_MAIN);
		lv_obj_set_style_text_font(panel->label, &lv_font_montserrat_bold_18, LV_PART_MAIN);
	} else
	if (typography == TYPOGRAPHY__SUBTITLE)
	{
		lv_obj_add_style(panel->label, &red_text_style, LV_PART_MAIN);
		lv_obj_set_style_text_font(panel->label, &lv_font_montserrat_bold_14, LV_PART_MAIN);
	}

	lv_obj_center(panel->label);
	lv_obj_align(panel->label, LV_ALIGN_TOP_RIGHT, 0, LV_PART_MAIN);
	lv_obj_set_style_text_align(panel->label, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
}


void title_panel_set_text(title_panel_t * panel, const char * text)
{
    lv_label_set_text(panel->label, text);
}
