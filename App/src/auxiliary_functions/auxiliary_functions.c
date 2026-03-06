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


/* Private defines -----------------------------------------------------------*/
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif





bool motor_params_equal(const motor_params_t * a, const motor_params_t * b)
{
	return (a->state        == b->state        &&
		    a->target_type  == b->target_type  &&
		    a->target_unit  == b->target_unit  &&
		    a->target_value == b->target_value &&
		    a->flow_rate    == b->flow_rate    &&
		    a->flow_unit    == b->flow_unit);
}




double get_volumetric_gain_full_mode(double syringe_diameter_mm)
{
	const double lead_screw_pitch = 2.0;
	const double step_per_revolution_full_mode = 200.0;

	double area = M_PI * syringe_diameter_mm * syringe_diameter_mm / 4.0;
	double volume_per_rev_mm3 = area * lead_screw_pitch;               // mm³
	double volume_per_rev_ml = volume_per_rev_mm3 / 1000.0;            // mL
	double volumetric_gain = volume_per_rev_ml / (step_per_revolution_full_mode); // mL per step
	return volumetric_gain;
}




double convert_to_ml_per_sec(double flow_rate, unit_t flow_unit)
{
    double flow_rate_ml_per_sec = 0.0;

    switch (flow_unit)
    {
	case UNIT__ML_PER_HOUR:
		flow_rate_ml_per_sec = flow_rate / 3600.0;
		break;

	case UNIT__UL_PER_HOUR:
		flow_rate_ml_per_sec = flow_rate / (1000.0 * 3600.0);
		break;

	case UNIT__ML_PER_MIN:
		flow_rate_ml_per_sec = flow_rate / 60.0;
		break;

	case UNIT__UL_PER_MIN:
		flow_rate_ml_per_sec = flow_rate / (1000.0 * 60.0);
		break;

	case UNIT__ML_PER_SEC:
		flow_rate_ml_per_sec = flow_rate;
		break;

	case UNIT__UL_PER_SEC:
		flow_rate_ml_per_sec = flow_rate / 1000.0;
		break;

	default:
		flow_rate_ml_per_sec = 0.0;
		break;
    }

    return flow_rate_ml_per_sec;
}




double convert_target_to_ml(target_t target_type, double target_value, unit_t target_unit, double flow_rate_ml_per_s)
{
    double volume_target_value_ml = 0.0;

    switch (target_type)
    {
    // TARGET TYPE = VOLUME
    case TARGET__VOLUME:
    {
    	switch (target_unit)
    	{
    	// TARGET UNIT = ML
		case UNIT__UL:
			volume_target_value_ml = target_value / 1000.0;
			break;

		case UNIT__ML:
			volume_target_value_ml = target_value;
			break;

		default:
			break;
    	}
    	break;
    }

    // TARGET TYPE = TIME
	case TARGET__TIME:
	{
		double time_target_value_sec = 0.0;

		switch (target_unit)
		{
		// TARGET UNIT = SEC
		case UNIT__SEC:
			time_target_value_sec = target_value;
			break;

		// TARGET UNIT = MIN
		case UNIT__MIN:
			time_target_value_sec = target_value * 60.0;
			break;

		// TARGET UNIT = HOUR
		case UNIT__HOUR:
			time_target_value_sec = target_value * 3600.0;
			break;

		default:
			break;
		}

		volume_target_value_ml = flow_rate_ml_per_s * time_target_value_sec;
		break;
	}


	default:
		volume_target_value_ml = 0.0;
		break;
    }

    return volume_target_value_ml;
}




microstep_t select_microstep(double flow_rate_ml_per_sec, double discrete_volumetric_gain_full_mode)
{
    const int microsteps[] = {32,16,8,4,2,1};
    const int n = 6;

    const double PPS_MIN = 5.0;
    const double PPS_MAX = 500.0;

    for(int i = 0; i < n; i++)
    {
        int mu = microsteps[i];

        double pps = (flow_rate_ml_per_sec * mu) / discrete_volumetric_gain_full_mode;

        if(pps >= PPS_MIN && pps <= PPS_MAX)
        {
            return (microstep_t)mu;
        }
    }

    return (microstep_t)1;  // fallback
}
