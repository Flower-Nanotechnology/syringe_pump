/*
 ******************************************************************************
 * @file           : touchpad_read_lvgl_callback.h
 * @brief          : Callback to add touch read as a input device in lvgl
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */


#ifndef INCLUDE_TOUCH_TOUCHPAD_READ_LVGL_CALLBACK_H_
#define INCLUDE_TOUCH_TOUCHPAD_READ_LVGL_CALLBACK_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <lvgl.h>
#include <xpt2046.h>


/* Exported functions prototypes ---------------------------------------------*/
void touchpad_read_lvgl_callback(lv_indev_t * indev, lv_indev_data_t * data, XPT2046_Handler * touch_handler);


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_TOUCH_TOUCHPAD_READ_LVGL_CALLBACK_H_ */
