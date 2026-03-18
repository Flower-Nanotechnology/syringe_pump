/*
 ******************************************************************************
 * @file           : enum_types.h
 * @brief          : Enum types
 ******************************************************************************
 *
 * Author: Thiago Oliveira
 *   Date: March, 2026
 *
 ******************************************************************************
 */

#ifndef INCLUDE_SYSTEM_ENUM_TYPES_H_
#define INCLUDE_SYSTEM_ENUM_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif


/* CHANNEL TYPE --------------------------------------------------------------*/
typedef enum {
	CHANNEL__CH1,
	CHANNEL__CH2,
	CHANNEL__CH1_AND_CH2,
	CHANNEL__NO_CHANNEL,
	CHANNEL__MICROFLUIDICS
} channel_t;



/* CHANNEL STATE TYPE --------------------------------------------------------*/
typedef enum {
	CHANNEL_STATE__INFUSING,
	CHANNEL_STATE__STOPPED,
	CHANNEL_STATE__PAUSED,
	CHANNEL_STATE__GO_BACKWARD,
	CHANNEL_STATE__GO_FORWARD
} channel_state_t;



/* SETTING OPTION TYPE -------------------------------------------------------*/
typedef enum {
	SETTING_OPTION__NO_OPTION,
	SETTING_OPTION__SET_TARGET,
	SETTING_OPTION__SET_FLOW_RATE,
	SETTING_OPTION__SET_SYRINGE_DIAMETER,
} setting_option_t;



/* UNIT TYPE -----------------------------------------------------------------*/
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



/* PUMP MODE TYPE ------------------------------------------------------------*/
typedef enum {
	PUMP_MODE__INJECTION,
	PUMP_MODE__MICROFLUIDICS
} pump_mode_t;



/* TARGET TYPE ---------------------------------------------------------------*/
typedef enum {
	TARGET__VOLUME,
	TARGET__TIME
} target_t;



/* SCREEN TYPE ---------------------------------------------------------------*/
typedef enum {
	SCREEN__NO_SCREEN,
	SCREEN__MAIN_SCREEN_INJECTION,
	SCREEN__MAIN_SCREEN_MICROFLUIDICS,
	SCREEN__CHANNEL_STATE,
	SCREEN__SETTINGS,
	SCREEN__SELECT_CHANNEL_TARGET,
	SCREEN__SELECT_CHANNEL_FLOW_RATE,
	SCREEN__SELECT_CHANNEL_SYRINGE_DIAMETER,
	SCREEN__SET_TARGET,
	SCREEN__SET_FLOW_RATE,
	SCREEN__SET_SYRINGE_DIAMETER,
	SCREEN__SELECT_MICROFLUIDICS_PARAM_TO_SET,
	SCREEN__SET_TOTAL_FLOW_RATE,
	SCREEN__SET_FLOW_RATE_RATIO,
} screen_t;


/* MICROSTEP TYPE ------------------------------------------------------------*/
typedef enum {
	MICROSTEP__1 = 1,
	MICROSTEP__2 = 2,
	MICROSTEP__4 = 4,
	MICROSTEP__8 = 8,
	MICROSTEP__16 = 16,
	MICROSTEP__32 = 32
} microstep_t;


#ifdef __cplusplus
}
#endif

#endif /* INCLUDE_SYSTEM_ENUM_TYPES_H_ */
