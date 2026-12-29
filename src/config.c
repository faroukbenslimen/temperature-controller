#include "config.h"

void config_defaults(Config *cfg)
{
    cfg->seuil_min = 18.0;
    cfg->seuil_max = 26.0;
    cfg->intervalle_mesure = 5;
    cfg->marge_niveau1 = 2.0;
    cfg->marge_niveau2 = 5.0;
    cfg->alertes_consecutives = 3;
}
