#ifndef CONFIG_H
#define CONFIG_H

#include "common.h"

void config_defaults(Config *cfg);

  int  config_validate(const Config *cfg);

  int  config_save(const char *path, const Config *cfg);

  int  config_load(const char *path, Config *cfg);

#endif
