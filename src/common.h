#ifndef COMMON_H
#define COMMON_H

#include <time.h>

#define CONFIG_PATH "config.txt"
#define LOG_PATH    "mesures.log"
#define REPORT_PATH "rapport_journalier.txt"

typedef struct {
    double seuil_min, seuil_max;
    int    intervalle_mesure;            /* seconds */
    double marge_niveau1, marge_niveau2; /* °C beyond a threshold */
    int    alertes_consecutives;
} Config;

typedef struct { time_t ts; double temperature; } Measurement;
typedef enum { STATE_OK, STATE_TOO_LOW, STATE_TOO_HIGH } State;
typedef enum { LEVEL_NONE = 0, LEVEL_1 = 1, LEVEL_2 = 2, LEVEL_3 = 3 } AlertLevel;
typedef enum { ACTION_NONE, ACTION_HEATING, ACTION_COOLING,
               ACTION_FORCED_HEATING, ACTION_FORCED_COOLING } Action;

#endif
