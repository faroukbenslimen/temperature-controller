#include "decision.h"

State decision_evaluate(const Config *cfg, double temp)
{
    if (temp < cfg->seuil_min) return STATE_TOO_LOW;
    if (temp > cfg->seuil_max) return STATE_TOO_HIGH;
    return STATE_OK;
}
