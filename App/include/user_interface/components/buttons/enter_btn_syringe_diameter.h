/*
 ******************************************************************************
 * @file           : enter_btn_syringe_diameter.h
 * @brief          : Enter button create function with stylization for syringe
 *                   diameter screen
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2026
 *
 ******************************************************************************
 */


#ifndef INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_SYRINGE_DIAMETER_H_
#define INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_SYRINGE_DIAMETER_H_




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
	double   * current_syringe_diameter_value_ptr;
	double   * selected_syringe_diameter_value_ptr;

	update_ui_cb_t update_ui_cb;
} enter_btn_syringe_diameter_cb_ctx_t;


/* Exported functions prototypes ---------------------------------------------*/
void enter_btn_syringe_diameter_create(lv_obj_t * screen, btn_t * enter_btn);
void enter_btn_syringe_diameter_set_cb_ctx(btn_t * enter_btn, enter_btn_syringe_diameter_cb_ctx_t * enter_btn_ctx);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_USER_INTERFACE_COMPONENTS_BUTTONS_ENTER_BTN_SYRINGE_DIAMETER_H_ */
