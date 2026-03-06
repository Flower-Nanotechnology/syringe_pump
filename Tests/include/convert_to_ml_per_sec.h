#ifndef CONVERT_TO_ML_PER_SEC_H__
#define CONVERT_TO_ML_PER_SEC_H__


// TYPEDEFS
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


// PUBLIC FUNCTION PROTOTYPES
double convert_to_ml_per_sec(double flow_rate, unit_t flow_unit);


#endif /* CONVERT_TO_ML_PER_SEC_H__ */