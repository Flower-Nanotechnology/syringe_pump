

/* Private includes ----------------------------------------------------------*/

#include <type_defines.h>


pump_mode_t current_operation_mode = PUMP_MODE__INJECTION;



/* =========================================
 *    MOTOR CONTROL
 * ========================================= */


/* MOTOR STATUS -----------------------------*/

channel_state_t channel_state_ch1 = CHANNEL_STATE__STOPPED;
channel_state_t channel_state_ch2 = CHANNEL_STATE__STOPPED;
channel_state_t channel_state_uf  = CHANNEL_STATE__STOPPED;


/* TARGET -----------------------------------*/

// CHANNEL 1
target_t current_target_type_ch1   =  TARGET__VOLUME;     // TARGET TYPE     = VOLUME
double   current_target_value_ch1  =  0.0;                // TARGET VALUE    = 0.0
unit_t   current_target_unit_ch1   =  UNIT__ML;           // TARGET UNIT     = mL

// CHANNEL 2
target_t current_target_type_ch2   = TARGET__VOLUME;      // TARGET TYPE     = VOLUME
double   current_target_value_ch2  = 0.0;                 // TARGET VALUE    = 0.0
unit_t   current_target_unit_ch2   = UNIT__ML;            // TARGET UNIT     = mL

// MICROFLUIDICS
target_t current_target_type_uf  = TARGET__VOLUME;        // TARGET TYPE     = VOLUME
double   current_target_value_uf = 0.0;                   // TARGET VALUE    = 0.0
unit_t   current_target_unit_uf  = UNIT__ML;              // TARGET UNIT     = mL


/* FLOW RATE --------------------------------*/

// CHANNEL 1
double current_flow_rate_ch1 = 0.0;                       // FLOW RATE = 0.0
unit_t current_flow_unit_ch1 = UNIT__ML_PER_MIN;          // FLOW UNIT = mL/min

// CHANNEL 2
double current_flow_rate_ch2 = 0.0;                       // FLOW RATE = 0.0
unit_t current_flow_unit_ch2 = UNIT__ML_PER_MIN;          // FLOW UNIT = mL/min

double current_tfr = 0.0;                                 // TOTAL FLOW RATE = 0.0
unit_t current_tfr_unit = UNIT__ML_PER_MIN;               // TFR UNIT = mL/min


/* SYRINGE DIAMETER ----------------------------------------------------------*/

double current_syringe_diameter_ch1 = 14.5;               // SYRING DIAMETER = 14.5 [mm]
double current_syringe_diameter_ch2 = 14.5;               // SYRING DIAMETER = 14.5 [mm]


/* MICROFLUIDICS MODE --------------------------------------------------------*/

frr_t current_frr = {                                     // FLOW RATE RATIO = 1:1
	.ch1 = 1,
	.ch2 = 1
};


/* MOTORS INFO STRUCT --------------------------------------------------------*/

motor_params_t ch1_params = {
	.state        = CHANNEL_STATE__STOPPED,
	.target_type  = TARGET__VOLUME,
	.target_value = 0.0,
	.target_unit  = UNIT__ML,
	.flow_rate    = 0.0,
	.flow_unit    = UNIT__ML_PER_MIN
};

motor_params_t ch2_params = {
	.state        = CHANNEL_STATE__STOPPED,
	.target_type  = TARGET__VOLUME,
	.target_value = 0.0,
	.target_unit  = UNIT__ML,
	.flow_rate    = 0.0,
	.flow_unit    = UNIT__ML_PER_MIN
};

motor_params_t uf_params = {
	.state        = CHANNEL_STATE__STOPPED,
	.target_type  = TARGET__VOLUME,
	.target_value = 0.0,
	.target_unit  = UNIT__ML,
	.flow_rate    = 0.0,
	.flow_unit    = UNIT__ML_PER_MIN
};


int run_ch1 = 0;
int run_ch2 = 0;



/* =========================================
 *    USER INTERFACE
 * ========================================= */

screen_t current_screen  = SCREEN__MAIN_SCREEN_INJECTION;
screen_t previous_screen = SCREEN__MAIN_SCREEN_INJECTION;












