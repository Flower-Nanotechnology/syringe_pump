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

#ifndef INCLUDE_AUXILIARY_FUNCTIONS_MOTOR_PARAMS_EQUAL_H_
#define INCLUDE_AUXILIARY_FUNCTIONS_MOTOR_PARAMS_EQUAL_H_


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <control_params_defines.h>
#include <stdbool.h>


/* Public functions ----------------------------------------------------------*/
bool motor_params_equal(const motor_params_t * a, const motor_params_t * b);


#ifdef __cplusplus
}
#endif


#endif /* INCLUDE_AUXILIARY_FUNCTIONS_MOTOR_PARAMS_EQUAL_H_ */
