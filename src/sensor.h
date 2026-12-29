#ifndef SENSOR_H
#define SENSOR_H

#include "common.h"

void sensor_init(int fixed_mode, double fixed_value, unsigned int seed);
int  sensor_read(Measurement *m);

#endif
