/*
 ******************************************************************************
 * @file           : motor_params_equal.c
 * @brief          : Function to compare two motor_params_t structs
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */



/* Private includes ----------------------------------------------------------*/
#include <motor_params_equal.h>



/* Public function -----------------------------------------------------------*/
bool motor_params_equal(const motor_params_t * a, const motor_params_t * b)
{
	return (a->state        == b->state &&
		    a->target_type  == b->target_type &&
		    a->target_unit  == b->target_unit &&
		    a->target_value == b->target_value &&
		    a->flow_rate    == b->flow_rate &&
		    a->flow_unit    == b->flow_unit);

}
