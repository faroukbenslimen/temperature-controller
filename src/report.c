#include "report.h"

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
