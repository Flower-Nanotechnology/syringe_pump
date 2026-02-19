/*
 ******************************************************************************
 * @file           : create_screens.c
 * @brief          : Function to create all screens in stack
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */


/* Includes ------------------------------------------------------------------*/
#include "create_screens.h"

// SCREENS
#include "main_screen.h"
#include "settings_screen.h"
#include "select_channel_screen.h"
#include "set_target_screen.h"
#include "set_flow_rate_screen.h"
#include "set_syringe_diameter_screen.h"





void create_screens(void)
{
	main_screen_create();
	settings_screen_create();
	select_channel_screen_create();
	set_target_screen_create();
	set_flow_rate_screen_create();
	set_syringe_diameter_screen_create();
}
