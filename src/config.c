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

  int config_validate(const Config *cfg)
  {
      if (cfg->seuil_min >= cfg->seuil_max) return -1;
      if (cfg->intervalle_mesure <= 0) return -1;
      if (cfg->marge_niveau1 <= 0 || cfg->marge_niveau1 >= cfg->marge_niveau2) return -1;
      if (cfg->alertes_consecutives < 1) return -1;
      return 0;
  }
