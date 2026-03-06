// INCLUDES
#include <select_microstep.h>

#include <stdbool.h>
#include <stdio.h>


int select_microstep(double flow_rate_ml_per_sec, double volumetric_gain_full_mode)
{
    const int microsteps[] = {32,16,8,4,2,1};
    const int n = 6;

    const double PPS_MIN = 5.0;
    const double PPS_MAX = 500.0;

    for(int i = 0; i < n; i++)
    {
        int mu = microsteps[i];

        double pps = (flow_rate_ml_per_sec * mu) / volumetric_gain_full_mode;

        if(pps >= PPS_MIN && pps <= PPS_MAX)
        {
            return mu;
        }
    }

    return 1;  // fallback
}