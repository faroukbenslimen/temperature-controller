#include "sensor.h"
#include <time.h>

static int    g_fixed_mode = 0;
static double g_fixed_value = 0.0;

void sensor_init(int fixed_mode, double fixed_value, unsigned int seed)
{
    (void)seed;
    g_fixed_mode = fixed_mode;
    g_fixed_value = fixed_value;
}

int sensor_read(Measurement *m)
{
    if (m == NULL) return -1;
    m->ts = time(NULL);
    m->temperature = g_fixed_mode ? g_fixed_value : 22.0;
    return 0;
}
