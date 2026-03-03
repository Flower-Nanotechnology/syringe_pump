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
double get_K_fullmode(double syringe_diameter);
double get_flow_rate_ml_per_min(double flow_rate, unit_t flow_unit);

#ifdef __cplusplus
}
#endif


#endif /* INCLUDE_AUXILIARY_FUNCTIONS_AUXILIARY_FUNCTIONS_H_ */
