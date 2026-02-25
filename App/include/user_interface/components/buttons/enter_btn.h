/*
 ******************************************************************************
 * @file           : enter_btn.h
 * @brief          : Enter button create function with stylization
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */


#ifndef INCLUDE_SCREENS_BUTTONS_ENTER_BTN_H_
#define INCLUDE_SCREENS_BUTTONS_ENTER_BTN_H_


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "lvgl.h"
#include "btn_defines.h"
#include "type_defines.h"


/* type definitions ----------------------------------------------------------*/
typedef void (* update_ui_cb_t)(void);

typedef struct {
	double * current_flow_rate_ptr;
	unit_t * current_flow_unit_ptr;
	double * selected_flow_rate;
	unit_t * selected_flow_unit;
	update_ui_cb_t update_ui_cb;

} enter_btn_cb_ctx_t;


/* Exported functions prototypes ---------------------------------------------*/
void enter_btn_create(lv_obj_t * screen, btn_t * enter_btn);
void enter_btn_set_cb_ctx(btn_t * enter_btn, enter_btn_cb_ctx_t * enter_btn_ctx);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SCREENS_BUTTONS_ENTER_BTN_H_ */
