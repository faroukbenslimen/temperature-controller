#include <assert.h>
#include <stdio.h>
#include "config.h"

static void test_config_defaults(void)
{
    Config cfg;
    config_defaults(&cfg);
    assert(cfg.seuil_min == 18.0);
    assert(cfg.seuil_max == 26.0);
    assert(cfg.intervalle_mesure == 5);
    assert(cfg.marge_niveau1 == 2.0);
    assert(cfg.marge_niveau2 == 5.0);
    assert(cfg.alertes_consecutives == 3);
}

int main(void)
{
    test_config_defaults();
    printf("All tests passed\n");
    return 0;
}
