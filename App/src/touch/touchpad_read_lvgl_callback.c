/*
 ******************************************************************************
 * @file           : touchpad_read_lvgl_callback.c
 * @brief          : Callback to add touch read as a input device in lvgl
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */


/* Includes ------------------------------------------------------------------*/
#include <touchpad_read_lvgl_callback.h>



/* Private includes ----------------------------------------------------------*/
#include <main.h>
#include <calibrate_touch.h>



/* Public functions ----------------------------------------------------------*/

void touchpad_read_lvgl_callback(
		lv_indev_t * indev, lv_indev_data_t * data, XPT2046_Handler * touch_handler)
{
	if (touch_handler->click)
	{
		tPoint display_point;
		XPT2046_ConvertPoint(&display_point, &touch_handler->point, &touch_handler->coef);

		data->point.x = (int16_t)display_point.y;
		data->point.y = LCD_V_RES - (int16_t)display_point.x;
		data->state = LV_INDEV_STATE_PRESSED;

#if DEBUG_TOUCH
		if(ui_touch_marker != NULL)
		{
			lv_obj_set_pos(ui_touch_marker, (int16_t)display_point.x - 5, (int16_t)display_point.y - 5);
		}
#endif // DEBUG_TOUCH

		touch_handler->click = 0;
	}
	else
	{
		data->state = LV_INDEV_STATE_RELEASED;
	}
}
