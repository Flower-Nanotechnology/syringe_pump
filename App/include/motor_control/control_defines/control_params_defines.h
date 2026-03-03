/*
 ******************************************************************************
 * @file           : control_params_defines.h
 * @brief          : Control parameters defines
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_MOTOR_CONTROL_CONTROL_DEFINES_CONTROL_PARAMS_DEFINES_H_
#define INCLUDE_MOTOR_CONTROL_CONTROL_DEFINES_CONTROL_PARAMS_DEFINES_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <enum_types.h>
#include <stdbool.h>
#include <stdint.h>


/* FLOW RATE RATIO STRUCT ------------*/
typedef struct {
	int ch1;
	int ch2;
} frr_t;


/* MOTOR PARAMS STRUCT ---------------*/
typedef struct {
	channel_state_t state;

	target_t target_type;
	double target_value;
	unit_t target_unit;

	double flow_rate;
	unit_t flow_unit;

} motor_params_t;


/* MOTOR PROGRESS STRUCT -------------*/
typedef struct {
    uint32_t total_steps_target;
    uint32_t current_steps;
    bool is_target_reached;
} motor_target_control_t;


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_MOTOR_CONTROL_CONTROL_DEFINES_CONTROL_PARAMS_DEFINES_H_ */
