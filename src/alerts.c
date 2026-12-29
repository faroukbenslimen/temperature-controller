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

  static int g_required = 1;
  static int g_consecutive = 0;

  void alerts_init(int required_consecutive)
  {
      g_required = required_consecutive < 1 ? 1 : required_consecutive;
      g_consecutive = 0;
  }

  AlertLevel alerts_update(const Config *cfg, State state, double temp)
  {
      if (state == STATE_OK) {
          g_consecutive = 0;
          return LEVEL_NONE;
      }
      g_consecutive++;
      if (g_consecutive < g_required) return LEVEL_NONE;
      return alert_compute_level(cfg, state, temp);
  }
