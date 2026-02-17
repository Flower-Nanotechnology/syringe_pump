/*
 ******************************************************************************
 * @file           : init_styles.c
 * @brief          : Function to initialize all styles
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: January, 2026
 *
 ******************************************************************************
 */


/* Private includes ----------------------------------------------------------*/
#include "init_styles.h"

/* Includes ------------------------------------------------------------------*/
#include "styles.h"
#include "decorator_styles.h"
#include "solid_color_bg_styles.h"
#include "text_styles.h"


void init_styles(void)
{
	styles_init();
	decorator_styles_init();
	solid_color_bg_styles_init();
	text_styles_init();
}

