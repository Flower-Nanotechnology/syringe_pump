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





void create_screens(void)
{
	main_screen_create();
	settings_screen_create();
}
