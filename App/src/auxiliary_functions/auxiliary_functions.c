/*
 ******************************************************************************
 * @file           : auxiliary_functions.c
 * @brief          : Auxiliary functions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */



/* Includes ------------------------------------------------------------------*/
#include <auxiliary_functions.h>


/* Private includes ----------------------------------------------------------*/
#include <main.h>


/* Public functions ----------------------------------------------------------*/


bool motor_params_equal(const motor_params_t * a, const motor_params_t * b)
{
	return (a->state        == b->state        &&
		    a->target_type  == b->target_type  &&
		    a->target_unit  == b->target_unit  &&
		    a->target_value == b->target_value &&
		    a->flow_rate    == b->flow_rate    &&
		    a->flow_unit    == b->flow_unit);

}



double get_K_fullmode(double syringe_diameter)
{
	double K;
	K = syringe_diameter * syringe_diameter * LEAD_SCREW_PITCH;
	K = K * 6 * M_PI;
	K = K / 80000;
	return K;
}




double get_flow_rate_ml_per_min(double flow_rate, unit_t flow_unit)
{
	double flow_rate_ml_per_min;

	switch (flow_unit)
	{
	case UNIT__ML_PER_HOUR:
		flow_rate_ml_per_min = flow_rate / 60;
		break;
	case UNIT__UL_PER_HOUR:
		flow_rate_ml_per_min = flow_rate / 60000;
		break;
	case UNIT__ML_PER_MIN:
		flow_rate_ml_per_min = flow_rate;
		break;
	case UNIT__UL_PER_MIN:
		flow_rate_ml_per_min = flow_rate / 1000;
		break;
	case UNIT__ML_PER_SEC:
		flow_rate_ml_per_min = flow_rate * 60;
		break;
	case UNIT__UL_PER_SEC:
		flow_rate_ml_per_min = (flow_rate * 60) / 1000;
		break;
	default:
		break;
	}

	return flow_rate_ml_per_min;
}





