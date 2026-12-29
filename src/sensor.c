#include "sensor.h"
#include <stdlib.h>
#include <time.h>

static int    g_fixed_mode = 0;
static double g_fixed_value = 0.0;
static double g_last_value = 22.0;

void sensor_init(int fixed_mode, double fixed_value, unsigned int seed)
{
    g_fixed_mode = fixed_mode;
    g_fixed_value = fixed_value;
    srand(seed != 0 ? seed : (unsigned int)time(NULL));
    g_last_value = 18.0 + ((double)rand() / RAND_MAX) * 8.0;
}

int sensor_read(Measurement *m)
{
    if (m == NULL) return -1;
    m->ts = time(NULL);
    if (g_fixed_mode) {
        m->temperature = g_fixed_value;
    } else {
        double step = ((double)rand() / RAND_MAX) * 3.0 - 1.5;
        double next = g_last_value + step;
        if (next < 10.0) next = 10.0;
        if (next > 40.0) next = 40.0;
        g_last_value = next;
        m->temperature = next;
    }
    return 0;
}
