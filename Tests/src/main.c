// PRIVATE INCLUDES
#include <stdio.h>

#include <get_volumetric_gain.h>
#include <convert_to_ml_per_sec.h>
#include <select_microstep.h>


#define TEST_VOLUMETRIC_GAIN 1
#define TEST_CONVERT_TO_ML_PER_SEC 1
#define TEST_SELECT_MICROSTEP 1

int main(int argc, char * argv[])
{
    /* ------------------------------------------------------ */

    /* 1. GET DISCRETE VOLUMETRIC GAIN */

    double syringe_diameter_mm = 14.5;
    double lead_screw_pitch_mm = 2;
    int step_per_revolution_full_mode = 200;

    double discrete_volumetric_gain_full_mode = get_volumetric_gain(syringe_diameter_mm, lead_screw_pitch_mm, step_per_revolution_full_mode);

#if TEST_VOLUMETRIC_GAIN

    printf("syringe diameter = %.2f mm\n", syringe_diameter_mm);
    printf("lead screw pitch = %.2f mm\n", lead_screw_pitch_mm);
    printf("step per revolution @ full mode = %d steps\n", step_per_revolution_full_mode);

    printf("\n==>   discrete volumetric gain @ full mode = %.6f\n", discrete_volumetric_gain_full_mode);

#endif

    /* ------------------------------------------------------ */

    double flow_rate = 10.0;
    unit_t flow_unit = UNIT__ML_PER_MIN;

    double flow_rate_ml_per_sec = convert_to_ml_per_sec(flow_rate, flow_unit);

#if TEST_CONVERT_TO_ML_PER_SEC

    printf("\n\nflow rate = %.6f\n", flow_rate);

    switch (flow_unit)
    {
        case UNIT__UL_PER_SEC:
        printf("flow unit = uL/sec\n");
        break;
        case UNIT__UL_PER_MIN:
        printf("flow unit = uL/min\n");
        break;
        case UNIT__UL_PER_HOUR:
        printf("flow unit = uL/hour\n");
        break;
        case UNIT__ML_PER_SEC:
        printf("flow unit = mL/sec\n");
        break;
        case UNIT__ML_PER_MIN:
        printf("flow unit = mL/min\n");
        break;
        case UNIT__ML_PER_HOUR:
        printf("flow unit = mL/hour\n");
        break;
        default:
        break;
    }

    printf("\n==>   flow rate = %.8f mL/sec\n", flow_rate_ml_per_sec);

#endif

    /* ------------------------------------------------------ */

    int microstep = select_microstep(flow_rate_ml_per_sec, discrete_volumetric_gain_full_mode);

    #if TEST_SELECT_MICROSTEP
    printf("\n==>    microstep = %d\n", microstep);
#endif


    /* ------------------------------------------------------ */
}