#define _POSIX_C_SOURCE 200809L
#include "common.h"
#include "config.h"
#include "sensor.h"
#include "decision.h"
#include "logger.h"
#include "alerts.h"
#include "actuator.h"
#include "report.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static volatile sig_atomic_t g_stop = 0;

static void handle_stop(int sig)
{
    (void)sig;
    g_stop = 1;
}

static void print_help(void)
{
    printf("Usage: controleur [options]\n"
           "  --help                Show this help\n"
           "  --version             Show version\n"
           "  --config <file>       Config file (default: config.txt)\n"
           "  --fixed <temp>        Use a fixed temperature\n"
           "  --iterations <N>      Number of readings (default: until Ctrl+C)\n"
           "  --test                Fixed 30.5, 5 readings, no waiting\n"
           "Example: controleur --test\n");
}

static const char *state_label(State s)
{
    switch (s) {
    case STATE_OK: return "OK";
    case STATE_TOO_LOW: return "TOO_LOW";
    case STATE_TOO_HIGH: return "TOO_HIGH";
    }
    return "OK";
}

static const char *level_label(AlertLevel l)
{
    switch (l) {
    case LEVEL_NONE: return "NONE";
    case LEVEL_1: return "LEVEL_1 (slight exceedance)";
    case LEVEL_2: return "LEVEL_2 (moderate alert)";
    case LEVEL_3: return "LEVEL_3 (critical danger)";
    }
    return "NONE";
}

int main(int argc, char *argv[])
{
    const char *config_path = CONFIG_PATH;
    int fixed_mode = 0, iterations = -1, test_mode = 0, no_wait = 0;
    double fixed_value = 0.0;
    unsigned int seed = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) { print_help(); return 0; }
        else if (strcmp(argv[i], "--version") == 0) { printf("1.0\n"); return 0; }
        else if (strcmp(argv[i], "--test") == 0) {
            test_mode = 1; fixed_mode = 1; fixed_value = 30.5;
            iterations = 5; seed = 42; no_wait = 1;
        }
        else if (strcmp(argv[i], "--fixed") == 0 && i + 1 < argc) {
            fixed_mode = 1; fixed_value = atof(argv[++i]);
        }
        else if (strcmp(argv[i], "--iterations") == 0 && i + 1 < argc) {
            iterations = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--config") == 0 && i + 1 < argc) {
            config_path = argv[++i];
        }
        else {
            fprintf(stderr, "Unknown or incomplete option: %s (try --help)\n", argv[i]);
            return 2;
        }
    }
    if (test_mode) config_path = CONFIG_PATH;

    Config cfg;
    if (config_load(config_path, &cfg) != 0) {
        fprintf(stderr, "Cannot load or create config: %s\n", config_path);
        return 1;
    }
    sensor_init(fixed_mode, fixed_value, seed);
    alerts_init(cfg.alertes_consecutives);
    if (logger_open(LOG_PATH) != 0) {
        fprintf(stderr, "Cannot open log: %s\n", LOG_PATH);
        return 1;
    }
    Stats st;
    stats_init(&st);

    signal(SIGINT, handle_stop);
    signal(SIGTERM, handle_stop);

    int interval = no_wait ? 0 : cfg.intervalle_mesure;
    for (int i = 0; !g_stop && (iterations < 0 || i < iterations); i++) {
        if (i > 0 && interval > 0) sleep((unsigned int)interval);
        Measurement m;
        if (sensor_read(&m) != 0) break;
        State state = decision_evaluate(&cfg, m.temperature);
        AlertLevel level = alerts_update(&cfg, state, m.temperature);
        Action action = actuator_decide(state, level);
        printf("Reading %d: %.2f C | %s | %s | %s\n",
               i + 1, m.temperature, state_label(state), level_label(level), actuator_name(action));
        if (logger_write(&m, state, level, action) != 0)
            fprintf(stderr, "Warning: could not write log line\n");
        stats_update(&st, &m, level, cfg.intervalle_mesure);
    }

    if (report_write(REPORT_PATH, &cfg, &st) != 0)
        fprintf(stderr, "Warning: could not write report\n");
    printf("Total time in alert state: %d s\n", st.alert_seconds);
    logger_close();
    return 0;
}
