// INCLUDES
#include <get_volumetric_gain.h>

// PRIVATE INCLUDES
#include <math.h>
#include <stdio.h>

// PRIVATE DEFINES
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


double get_volumetric_gain(
	double syringe_diameter_mm, double lead_screw_pitch, int step_per_revolution_full_mode)
{
	double area = M_PI * syringe_diameter_mm * syringe_diameter_mm / 4.0;
	double volume_per_rev_mm3 = area * lead_screw_pitch;               // mm³
	double volume_per_rev_ml = volume_per_rev_mm3 / 1000.0;            // mL
	double volumetric_gain = volume_per_rev_ml / (step_per_revolution_full_mode); // mL per step
	return volumetric_gain;
}