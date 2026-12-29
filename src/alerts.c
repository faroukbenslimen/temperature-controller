#include "alerts.h"

AlertLevel alert_compute_level(const Config *cfg, State state, double temp)
{
    if (state == STATE_OK) return LEVEL_NONE;
    double d = (state == STATE_TOO_HIGH) ? temp - cfg->seuil_max
                                         : cfg->seuil_min - temp;
    if (d <= cfg->marge_niveau1) return LEVEL_1;
    if (d <= cfg->marge_niveau2) return LEVEL_2;
    return LEVEL_3;
}
