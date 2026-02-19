/*
 ******************************************************************************
 * @file           : title_panel.h
 * @brief          : Title panel create function with stylization
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */

#ifndef INCLUDE_SCREENS_PANELS_TITLE_PANEL_H_
#define INCLUDE_SCREENS_PANELS_TITLE_PANEL_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Type definitions ----------------------------------------------------------*/
typedef struct {
    lv_obj_t * bg;
    lv_obj_t * label;
} title_panel_t;

typedef enum {
	TYPOGRAPHY__TITLE,
	TYPOGRAPHY__SUBTITLE
} typography_t;


/* Exported function prototypes ----------------------------------------------*/
void title_panel_create(
		title_panel_t * panel, lv_obj_t * parent, int typography);
void title_panel_set_text(
		title_panel_t * panel, const char * text);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SCREENS_PANELS_TITLE_PANEL_H_ */
