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

// Main screen
#include <injection/main_screen_injection_mode.h>
#include <microfluidics/main_screen_microfluidics_mode.h>

// Setting screen
#include <general/settings_screen.h>

// Select channel
#include <general/select_channel_screen.h>

// Setting options
#include <general/set_target_screen.h>
#include <general/set_flow_rate_screen.h>
#include <general/set_syringe_diameter_screen.h>

#include <microfluidics/set_flow_rate_params_screen.h>
#include <microfluidics/set_flow_rate_ratio_screen.h>





void create_screens(void)
{
	main_screen_create__injection_mode__();
	main_screen_create__microfluidics_mode__();

	settings_screen_create();
	select_channel_screen_create();

	set_target_screen_create();
	set_flow_rate_screen_create();
	set_syringe_diameter_screen_create();

	set_flow_rate_params_screen_create();
	set_flow_rate_ratio_screen_create();
}
