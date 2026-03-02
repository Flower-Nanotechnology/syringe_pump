/*
 ******************************************************************************
 * @file           : enter_btn_target.h
 * @brief          : Enter button create function with stylization for target
 *                   screen
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2026
 *
 ******************************************************************************
 */


#ifndef INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_TARGET_H_
#define INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_TARGET_H_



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
	target_t * current_target_type_ptr;
	double   * current_target_value_ptr;
	unit_t   * current_target_unit_ptr;

	target_t * selected_target_type_ptr;
	double   * selected_target_value_ptr;
	unit_t   * selected_target_unit_ptr;

	motor_params_t * current_motor_params_ptr;

	update_ui_cb_t update_ui_cb;
} enter_btn_target_cb_ctx_t;


/* Exported functions prototypes ---------------------------------------------*/
void enter_btn_target_create(lv_obj_t * screen, btn_t * enter_btn);
void enter_btn_target_set_cb_ctx(btn_t * enter_btn, enter_btn_target_cb_ctx_t * enter_btn_ctx);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_TARGET_H_ */
