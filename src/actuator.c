#include "actuator.h"

Action actuator_decide(State state, AlertLevel level)
{
    if (level == LEVEL_NONE || state == STATE_OK) return ACTION_NONE;
    if (state == STATE_TOO_HIGH) {
        return level == LEVEL_3 ? ACTION_FORCED_COOLING : ACTION_COOLING;
    }
    return level == LEVEL_3 ? ACTION_FORCED_HEATING : ACTION_HEATING;
}

const char *actuator_name(Action action)
{
    switch (action) {
    case ACTION_NONE: return "NONE";
    case ACTION_HEATING: return "HEATING";
    case ACTION_COOLING: return "COOLING";
    case ACTION_FORCED_HEATING: return "FORCED_HEATING";
    case ACTION_FORCED_COOLING: return "FORCED_COOLING";
    }
    return "NONE";
}
