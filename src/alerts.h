#ifndef ALERTS_H
#define ALERTS_H

#include "common.h"

AlertLevel alert_compute_level(const Config *cfg, State state, double temp);

#endif
