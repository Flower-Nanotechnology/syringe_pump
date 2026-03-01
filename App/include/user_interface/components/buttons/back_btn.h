/*
 ******************************************************************************
 * @file           : back_btn.h
 * @brief          : Back button create function with stylization
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */


#ifndef INCLUDE_SCREENS_BUTTONS_BACK_BTN_H_
#define INCLUDE_SCREENS_BUTTONS_BACK_BTN_H_


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"
#include "btn_defines.h"


/* type definitions ----------------------------------------------------------*/

typedef void (* back_btn_cb_ptr_t)(int param);


typedef struct {
	back_btn_cb_ptr_t back_btn_cb_ptr;
	int param;
} back_btn_cb_ctx_t;


/* Exported functions prototypes ---------------------------------------------*/
void back_btn_create(lv_obj_t * screen, btn_t * back_btn);
void back_btn_set_cb_ctx(btn_t * back_btn, back_btn_cb_ctx_t * back_btn_cb_ctx);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SCREENS_BUTTONS_BACK_BTN_H_ */
