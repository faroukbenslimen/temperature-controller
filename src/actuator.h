#ifndef ACTUATOR_H
#define ACTUATOR_H

#include "common.h"

Action      actuator_decide(State state, AlertLevel level);
const char *actuator_name(Action action);

#endif
