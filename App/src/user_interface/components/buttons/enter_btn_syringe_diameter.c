/*
 ******************************************************************************
 * @file           : enter_btn_target.C
 * @brief          : Enter button create function with stylization for target
 *                   screen
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: February, 2025
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <enter_btn_syringe_diameter.h>


/* Private includes ----------------------------------------------------------*/

#include <cmsis_os.h>

// Styles
#include <text_styles.h>
#include <solid_color_bg_styles.h>

// Parameters
#include <ui_config.h>

// Type defines
#include <type_defines.h>



/* Exported variables --------------------------------------------------------*/
extern osMutexId_t channels_info_mutex_handle;



/* Private function prototypes -----------------------------------------------*/
static void enter_btn_event_cb(lv_event_t * e);



/* Exported functions --------------------------------------------------------*/

void enter_btn_syringe_diameter_create(lv_obj_t * screen, btn_t * enter_btn)
{
	/* BACK BUTTON BACKGROUND ----------------------------------------------------*/
	enter_btn->btn = lv_button_create(screen);
	lv_obj_add_style(enter_btn->btn, &green_bg_style, LV_PART_MAIN);
	lv_obj_set_size(enter_btn->btn, 49, 45);
	lv_obj_set_pos(enter_btn->btn, 69, 10);


	/* BACK BUTTON ICON ----------------------------------------------------------*/
	enter_btn->icon = lv_label_create(enter_btn->btn);
	lv_obj_remove_style_all(enter_btn->icon);
	lv_obj_add_style(enter_btn->icon, &white_text_style, LV_PART_MAIN);
	lv_obj_set_style_text_font(enter_btn->icon, &lv_font_montserrat_20, LV_PART_MAIN);
	lv_label_set_text(enter_btn->icon, LV_SYMBOL_OK);
	lv_obj_center(enter_btn->icon);
}



void enter_btn_syringe_diameter_set_cb_ctx(
		btn_t * enter_btn, enter_btn_syringe_diameter_cb_ctx_t * enter_btn_ctx)
{
	lv_obj_remove_event_cb(enter_btn->btn, enter_btn_event_cb);
	lv_obj_add_event_cb(enter_btn->btn, enter_btn_event_cb, LV_EVENT_CLICKED, enter_btn_ctx);
}





/* EVENT CALLBACK FUNCTIONS --------------------------------------------------*/

static void enter_btn_event_cb(lv_event_t * e)
{
	// Get back button callback context on the heap
	enter_btn_syringe_diameter_cb_ctx_t * ctx = lv_event_get_user_data(e);

    if (ctx == NULL ||
		ctx->current_syringe_diameter_value_ptr == NULL ||
		ctx->selected_syringe_diameter_value_ptr == NULL)
        return;

    // Save new value
    {
    	osMutexAcquire(channels_info_mutex_handle, osWaitForever);
    	*(ctx->current_syringe_diameter_value_ptr) = *(ctx->selected_syringe_diameter_value_ptr);
    	osMutexRelease(channels_info_mutex_handle);
    }

    // Update UI
    ctx->update_ui_cb();
}
