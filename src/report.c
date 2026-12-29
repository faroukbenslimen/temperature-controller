#define _POSIX_C_SOURCE 200809L
#include "report.h"
#include <stdio.h>
#include <time.h>

void stats_init(Stats *st)
{
    st->count = 0;
    st->sum = 0.0;
    st->min = 0.0;
    st->max = 0.0;
    for (int i = 0; i < 4; i++) st->alerts_by_level[i] = 0;
    st->alert_seconds = 0;
    st->first_ts = 0;
    st->last_ts = 0;
}

void stats_update(Stats *st, const Measurement *m, AlertLevel level, int interval_seconds)
{
    if (st->count == 0) {
        st->min = m->temperature;
        st->max = m->temperature;
        st->first_ts = m->ts;
    }
    st->count++;
    st->sum += m->temperature;
    if (m->temperature < st->min) st->min = m->temperature;
    if (m->temperature > st->max) st->max = m->temperature;
    st->last_ts = m->ts;
    if (level != LEVEL_NONE) {
        st->alerts_by_level[level]++;
        st->alert_seconds += interval_seconds;
    }
}

static void format_duration(int seconds, char *buf, size_t size)
{
    int h = seconds / 3600;
    int m = (seconds % 3600) / 60;
    int s = seconds % 60;
    snprintf(buf, size, "%02d:%02d:%02d", h, m, s);
}

int report_write(const char *path, const Config *cfg, const Stats *st)
{
    FILE *f = fopen(path, "w");
    if (f == NULL) return -1;
    char start[32] = "N/A", end[32] = "N/A", dur[16];
    struct tm tm;
    if (st->first_ts != 0 && localtime_r(&st->first_ts, &tm) != NULL)
        strftime(start, sizeof start, "%Y-%m-%d %H:%M:%S", &tm);
    if (st->last_ts != 0 && localtime_r(&st->last_ts, &tm) != NULL)
        strftime(end, sizeof end, "%Y-%m-%d %H:%M:%S", &tm);
    format_duration(st->alert_seconds, dur, sizeof dur);
    double avg = st->count > 0 ? st->sum / st->count : 0.0;
    int ok = fprintf(f,
        "=== DAILY REPORT ===\n"
        "Start: %s\n"
        "End: %s\n"
        "Readings: %d\n"
        "Average: %.2f\n"
        "Min: %.2f\n"
        "Max: %.2f\n"
        "Level 1 alerts: %d\n"
        "Level 2 alerts: %d\n"
        "Level 3 alerts: %d\n"
        "Total time in alert state: %s\n"
        "Thresholds: %.2f / %.2f, interval: %d s\n",
        start, end, st->count, avg, st->min, st->max,
        st->alerts_by_level[1], st->alerts_by_level[2], st->alerts_by_level[3],
        dur, cfg->seuil_min, cfg->seuil_max, cfg->intervalle_mesure) > 0;
    if (fclose(f) != 0) ok = 0;
    return ok ? 0 : -1;
}
