#include <string.h>
#include <stdlib.h>
#include <stdio.h>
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

  int config_save(const char *path, const Config *cfg)
  {
      FILE *f = fopen(path, "w");
      if (f == NULL) return config_save(path, cfg);
      int ok = fprintf(f,
          "# Intelligent temperature controller configuration\n"
          "seuil_min=%.2f\n"
          "seuil_max=%.2f\n"
          "intervalle_mesure=%d\n"
          "marge_niveau1=%.2f\n"
          "marge_niveau2=%.2f\n"
          "alertes_consecutives=%d\n",
          cfg->seuil_min, cfg->seuil_max, cfg->intervalle_mesure,
          cfg->marge_niveau1, cfg->marge_niveau2, cfg->alertes_consecutives) > 0;
      if (fclose(f) != 0) ok = 0;
      return ok ? 0 : -1;
  }

  int config_load(const char *path, Config *cfg)
  {
      config_defaults(cfg);
      FILE *f = fopen(path, "r");
      if (f == NULL) return config_save(path, cfg);

      char line[256];
      while (fgets(line, sizeof line, f) != NULL) {
          char *p = line;
          while (*p == ' ' || *p == '\t') p++;
          if (*p == '#' || *p == '\n' || *p == '\0') continue;
          char *eq = strchr(p, '=');
          if (eq == NULL) continue;
          *eq = '\0';
          char *value = eq + 1;
          char *end;
          if (strcmp(p, "seuil_min") == 0) {
              cfg->seuil_min = strtod(value, &end);
              if (end == value) { fclose(f); return -1; }
          } else if (strcmp(p, "seuil_max") == 0) {
              cfg->seuil_max = strtod(value, &end);
              if (end == value) { fclose(f); return -1; }
          } else if (strcmp(p, "intervalle_mesure") == 0) {
              cfg->intervalle_mesure = (int)strtol(value, &end, 10);
              if (end == value) { fclose(f); return -1; }
          } else if (strcmp(p, "marge_niveau1") == 0) {
              cfg->marge_niveau1 = strtod(value, &end);
              if (end == value) { fclose(f); return -1; }
          } else if (strcmp(p, "marge_niveau2") == 0) {
              cfg->marge_niveau2 = strtod(value, &end);
              if (end == value) { fclose(f); return -1; }
          } else if (strcmp(p, "alertes_consecutives") == 0) {
              cfg->alertes_consecutives = (int)strtol(value, &end, 10);
              if (end == value) { fclose(f); return -1; }
          }
      }
      fclose(f);
      return config_validate(cfg);
  }
