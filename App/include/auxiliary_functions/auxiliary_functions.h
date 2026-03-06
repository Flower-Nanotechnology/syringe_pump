/*
 ******************************************************************************
 * @file           : motor_params_equal.h
 * @brief          : Function to compare two motor_params_t structs
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_AUXILIARY_FUNCTIONS_AUXILIARY_FUNCTIONS_H_
#define INCLUDE_AUXILIARY_FUNCTIONS_AUXILIARY_FUNCTIONS_H_


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <type_defines.h>
#include <stdbool.h>


/* Public functions ----------------------------------------------------------*/
bool motor_params_equal(const motor_params_t * a, const motor_params_t * b);
double get_volumetric_gain_full_mode(double syringe_diameter_mm);
double convert_to_ml_per_sec(double flow_rate, unit_t flow_unit);
double convert_target_to_ml(target_t target_type, double target_value, unit_t target_unit, double flow_rate_ml_per_s);
microstep_t select_microstep(double flow_rate_ml_per_sec, double discrete_volumetric_gain_full_mode);

#ifdef __cplusplus
}
#endif


#endif /* INCLUDE_AUXILIARY_FUNCTIONS_AUXILIARY_FUNCTIONS_H_ */
