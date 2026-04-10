/*
 ******************************************************************************
 * @file           : enter_btn_flow_rate_ratio.h
 * @brief          : Enter button create function with stylization for flow
 *                   rate ratio screen
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */


#ifndef INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_FLOW_RATE_RATIO_H_
#define INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_FLOW_RATE_RATIO_H_


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <lvgl.h>
#include <btn_defines.h>
#include <type_defines.h>


/* type definitions ----------------------------------------------------------*/
typedef void (* update_ui_cb_t)(void);

typedef struct {
	frr_t * current_flow_rate_ratio_ptr;
	frr_t * selected_flow_rate_ratio_ptr;
} enter_btn_flow_rate_ratio_cb_ctx_t;


/* Exported functions prototypes ---------------------------------------------*/
void enter_btn_flow_rate_ratio_create(lv_obj_t * screen, btn_t * enter_btn);
void enter_btn_flow_rate_ratio_set_cb_ctx(btn_t * enter_btn, enter_btn_flow_rate_ratio_cb_ctx_t * enter_btn_ctx);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_FLOW_RATE_RATIO_H_ */
