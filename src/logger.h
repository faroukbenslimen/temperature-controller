#ifndef LOGGER_H
#define LOGGER_H

#include "common.h"

int  logger_open(const char *path);
void logger_close(void);

  int  logger_write(const Measurement *m, State s, AlertLevel l, Action a);

#endif
