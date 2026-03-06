// INCLUDES
#include <convert_to_ml_per_sec.h>



double convert_to_ml_per_sec(double flow_rate, unit_t flow_unit)
{
    double flow_rate_ml_per_sec = 0.0;

    switch (flow_unit)
    {
        case UNIT__ML_PER_HOUR:
            flow_rate_ml_per_sec = flow_rate / 3600.0;
            break;

        case UNIT__UL_PER_HOUR:
            flow_rate_ml_per_sec = flow_rate / (1000.0 * 3600.0);
            break;

        case UNIT__ML_PER_MIN:
            flow_rate_ml_per_sec = flow_rate / 60.0;
            break;

        case UNIT__UL_PER_MIN:
            flow_rate_ml_per_sec = flow_rate / (1000.0 * 60.0);
            break;

        case UNIT__ML_PER_SEC:
            flow_rate_ml_per_sec = flow_rate;
            break;

        case UNIT__UL_PER_SEC:
            flow_rate_ml_per_sec = flow_rate / 1000.0;
            break;

        default:
            flow_rate_ml_per_sec = 0.0;
            break;
    }

    return flow_rate_ml_per_sec;
}