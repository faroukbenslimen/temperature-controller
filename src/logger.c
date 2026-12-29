#define _POSIX_C_SOURCE 200809L
#include "logger.h"
#include <stdio.h>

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
