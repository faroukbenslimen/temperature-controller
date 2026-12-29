#ifndef REPORT_H
#define REPORT_H

#include "common.h"

typedef struct {
    int    count;
    double sum, min, max;
    int    alerts_by_level[4];
    int    alert_seconds;
    time_t first_ts, last_ts;
} Stats;

void stats_init(Stats *st);
void stats_update(Stats *st, const Measurement *m, AlertLevel level, int interval_seconds);
int  report_write(const char *path, const Config *cfg, const Stats *st);

#endif
