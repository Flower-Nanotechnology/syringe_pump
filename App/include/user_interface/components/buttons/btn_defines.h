/*
 ******************************************************************************
 * @file           : btn_defines.h
 * @brief          : Defines for button objects
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */


#ifndef INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_BTN_DEFINES_H_
#define INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_BTN_DEFINES_H_


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"


/* type definitions ----------------------------------------------------------*/

typedef struct {
	lv_obj_t * btn;
	lv_obj_t * icon;
} btn_t;


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_BTN_DEFINES_H_ */
