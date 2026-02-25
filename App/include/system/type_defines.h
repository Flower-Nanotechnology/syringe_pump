/*
 ******************************************************************************
 * @file           : type_definitions.h
 * @brief          : Type definitions
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: December, 2025
 *
 ******************************************************************************
 */

#ifndef INCLUDE_SYSTEM_TYPE_DEFINES_H_
#define INCLUDE_SYSTEM_TYPE_DEFINES_H_

#ifdef __cplusplus
extern "C" {
#endif

/* CHANNEL -----------------------------------------------------------------------*/
typedef enum {
	CHANNEL__CH1,
	CHANNEL__CH2,
	CHANNEL__NO_CHANNEL
} channel_t;


/* CHANNEL STATE -----------------------------------------------------------------*/
typedef enum {
	CHANNEL_STATE__RUNNING,
	CHANNEL_STATE__STOPPED
} channel_state_t;


/* SETTING OPTION ----------------------------------------------------------------*/
typedef enum {
	SETTING_OPTION__NO_OPTION,
	SETTING_OPTION__SET_TARGET,
	SETTING_OPTION__SET_FLOW_RATE,
	SETTING_OPTION__SET_SYRINGE_DIAMETER,
} setting_option_t;


/* UNIT --------------------------------------------------------------------------*/
typedef enum {

	/*----- FLOW RATE -----*/

	// per hour
	UNIT__ML_PER_HOUR,
	UNIT__UL_PER_HOUR,

	// per minute
	UNIT__ML_PER_MIN,
	UNIT__UL_PER_MIN,

	// per second
	UNIT__ML_PER_SEC,
	UNIT__UL_PER_SEC,


	/*----- VOLUME -----*/

	UNIT__UL,
	UNIT__ML,


	/*----- TIME -----*/

	UNIT__SEC,
	UNIT__MIN,
	UNIT__HOUR

} unit_t;


/* PUMP MODE ---------------------------------------------------------------------*/
typedef enum {
	PUMP_MODE__INJECTION,
	PUMP_MODE__MICROFLUIDICS
} pump_mode_t;


/* TARGET TYPE -------------------------------------------------------------------*/
typedef enum {
	TARGET__VOLUME,
	TARGET__TIME
} target_t;



#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SYSTEM_TYPE_DEFINES_H_ */
