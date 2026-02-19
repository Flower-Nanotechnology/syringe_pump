/*
 ******************************************************************************
 * @file           : title_block.h
 * @brief          : Structs used in blocks of different types of titles
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: Dezember, 2025
 *
 ******************************************************************************
 */

#ifndef INCLUDE_USER_INTERFACE_COMPONENTS_PANELS_TITLE_PANEL_STRUCT_H_
#define INCLUDE_USER_INTERFACE_COMPONENTS_PANELS_TITLE_PANEL_STRUCT_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* Type definitions ----------------------------------------------------------*/
typedef struct {
    lv_obj_t * bg;
    lv_obj_t * label;
} title_block_t;


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_COMPONENTS_PANELS_TITLE_PANEL_STRUCT_H_ */
