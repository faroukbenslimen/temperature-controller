#define _POSIX_C_SOURCE 200809L
#include "logger.h"
#include <stdio.h>
#include <time.h>

static FILE *g_log = NULL;

int logger_open(const char *path)
{
    g_log = fopen(path, "a");
    return g_log == NULL ? -1 : 0;
}

void logger_close(void)
{
    if (g_log != NULL) {
        fclose(g_log);
        g_log = NULL;
    }
}

  static const char *state_name(State s)
  {
      switch (s) {
      case STATE_OK: return "OK";
      case STATE_TOO_LOW: return "TOO_LOW";
      case STATE_TOO_HIGH: return "TOO_HIGH";
      }
      return "OK";
  }

  static const char *level_name(AlertLevel l)
  {
      switch (l) {
      case LEVEL_NONE: return "LEVEL_0";
      case LEVEL_1: return "LEVEL_1";
      case LEVEL_2: return "LEVEL_2";
      case LEVEL_3: return "LEVEL_3";
      }
      return "LEVEL_0";
  }

  static const char *action_name(Action a)
  {
      switch (a) {
      case ACTION_NONE: return "NONE";
      case ACTION_HEATING: return "HEATING";
      case ACTION_COOLING: return "COOLING";
      case ACTION_FORCED_HEATING: return "FORCED_HEATING";
      case ACTION_FORCED_COOLING: return "FORCED_COOLING";
      }
      return "NONE";
  }

  int logger_write(const Measurement *m, State s, AlertLevel l, Action a)
  {
      if (g_log == NULL || m == NULL) return -1;
      time_t t = m->ts;
      struct tm tm;
      char ts[32];
      if (localtime_r(&t, &tm) == NULL) return -1;
      if (strftime(ts, sizeof ts, "%Y-%m-%d %H:%M:%S", &tm) == 0) return -1;
      if (fprintf(g_log, "%s;%.2f;%s;%s;%s\n", ts, m->temperature,
                  state_name(s), level_name(l), action_name(a)) < 0) return -1;
      if (fflush(g_log) != 0) return -1;
      return 0;
  }
