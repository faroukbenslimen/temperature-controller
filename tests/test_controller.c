#include "report.h"
#include "actuator.h"
#include "alerts.h"
#include "logger.h"
#include "decision.h"
#include "sensor.h"
#include <stdlib.h>
#include <string.h>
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

  static void test_config_validate(void)
  {
      Config cfg;
      config_defaults(&cfg);
      assert(config_validate(&cfg) == 0);
      cfg.seuil_min = 30.0;
      assert(config_validate(&cfg) == -1);
      config_defaults(&cfg);
      cfg.intervalle_mesure = 0;
      assert(config_validate(&cfg) == -1);
  }

  static void test_config_save(void)
  {
      Config cfg;
      config_defaults(&cfg);
      assert(config_save("test_config.txt", &cfg) == 0);
      FILE *f = fopen("test_config.txt", "r");
      assert(f != NULL);
      char buf[256];
      int found = 0;
      while (fgets(buf, sizeof buf, f) != NULL) {
          if (strstr(buf, "seuil_min=18.00") != NULL) found = 1;
      }
      assert(found == 1);
      fclose(f);
      assert(remove("test_config.txt") == 0);
  }

  static void test_config_load(void)
  {
      Config in, out;
      config_defaults(&in);
      in.seuil_max = 30.5;
      in.intervalle_mesure = 2;
      assert(config_save("test_config.txt", &in) == 0);
      assert(config_load("test_config.txt", &out) == 0);
      assert(out.seuil_max == 30.5);
      assert(out.intervalle_mesure == 2);
      assert(remove("test_config.txt") == 0);

      FILE *f = fopen("test_bad.txt", "w");
      assert(f != NULL);
      fprintf(f, "intervalle_mesure=abc\n");
      fclose(f);
      assert(config_load("test_bad.txt", &out) == -1);
      assert(remove("test_bad.txt") == 0);
  }

  static void test_config_missing_file(void)
  {
      Config cfg;
      assert(config_load("config_absent_test.txt", &cfg) == 0);
      assert(cfg.seuil_min == 18.0);
      assert(cfg.seuil_max == 26.0);
      FILE *f = fopen("config_absent_test.txt", "r");
      assert(f != NULL);
      fclose(f);
      assert(remove("config_absent_test.txt") == 0);
  }

  static void test_sensor_fixed(void)
  {
      Measurement m;
      sensor_init(1, 30.5, 0);
      assert(sensor_read(&m) == 0);
      assert(m.temperature == 30.5);
      assert(m.ts > 0);
      assert(sensor_read(&m) == 0);
      assert(m.temperature == 30.5);
  }

  static void test_sensor_random(void)
  {
      Measurement a[5], b[5];
      sensor_init(0, 0.0, 42);
      for (int i = 0; i < 5; i++) assert(sensor_read(&a[i]) == 0);
      sensor_init(0, 0.0, 42);
      for (int i = 0; i < 5; i++) assert(sensor_read(&b[i]) == 0);
      for (int i = 0; i < 5; i++) {
          assert(a[i].temperature == b[i].temperature);
          assert(a[i].temperature >= 10.0 && a[i].temperature <= 40.0);
      }
      assert(a[0].temperature != a[1].temperature);
  }

  static void test_decision(void)
  {
      Config cfg;
      config_defaults(&cfg);
      assert(decision_evaluate(&cfg, 20.0) == STATE_OK);
      assert(decision_evaluate(&cfg, 18.0) == STATE_OK);
      assert(decision_evaluate(&cfg, 26.0) == STATE_OK);
      assert(decision_evaluate(&cfg, 17.0) == STATE_TOO_LOW);
      assert(decision_evaluate(&cfg, 29.0) == STATE_TOO_HIGH);
  }

  static void test_logger_open(void)
  {
      assert(logger_open("nonexistent_dir/log.txt") == -1);
      assert(logger_open("test_log.txt") == 0);
      logger_close();
      assert(remove("test_log.txt") == 0);
  }

  static void test_logger_write(void)
  {
      assert(logger_write(NULL, STATE_OK, LEVEL_NONE, ACTION_NONE) == -1);
      remove("test_log.txt");
      assert(logger_open("test_log.txt") == 0);
      Measurement m = { time(NULL), 30.5 };
      assert(logger_write(&m, STATE_TOO_HIGH, LEVEL_2, ACTION_COOLING) == 0);
      logger_close();
      FILE *f = fopen("test_log.txt", "r");
      assert(f != NULL);
      char line[256];
      assert(fgets(line, sizeof line, f) != NULL);
      assert(strstr(line, "30.50;TOO_HIGH;LEVEL_2;COOLING") != NULL);
      assert(line[4] == '-' && line[7] == '-' && line[13] == ':');
      fclose(f);
      assert(remove("test_log.txt") == 0);
  }

  static void test_alert_levels(void)
  {
      Config cfg;
      config_defaults(&cfg);
      assert(alert_compute_level(&cfg, STATE_OK, 20.0) == LEVEL_NONE);
      assert(alert_compute_level(&cfg, STATE_TOO_HIGH, 27.0) == LEVEL_1);
      assert(alert_compute_level(&cfg, STATE_TOO_HIGH, 29.0) == LEVEL_2);
      assert(alert_compute_level(&cfg, STATE_TOO_HIGH, 32.0) == LEVEL_3);
      assert(alert_compute_level(&cfg, STATE_TOO_LOW, 17.0) == LEVEL_1);
  }

  static void test_consecutive_alerts(void)
  {
      Config cfg;
      config_defaults(&cfg);
      alerts_init(3);
      assert(alerts_update(&cfg, STATE_TOO_HIGH, 29.0) == LEVEL_NONE);
      assert(alerts_update(&cfg, STATE_TOO_HIGH, 29.0) == LEVEL_NONE);
      assert(alerts_update(&cfg, STATE_TOO_HIGH, 29.0) == LEVEL_2);
      assert(alerts_update(&cfg, STATE_OK, 20.0) == LEVEL_NONE);
      assert(alerts_update(&cfg, STATE_TOO_HIGH, 29.0) == LEVEL_NONE);
      assert(alerts_update(&cfg, STATE_TOO_HIGH, 29.0) == LEVEL_NONE);
  }

  static void test_actuator(void)
  {
      assert(actuator_decide(STATE_OK, LEVEL_NONE) == ACTION_NONE);
      assert(actuator_decide(STATE_TOO_HIGH, LEVEL_1) == ACTION_COOLING);
      assert(actuator_decide(STATE_TOO_LOW, LEVEL_2) == ACTION_HEATING);
      assert(actuator_decide(STATE_TOO_HIGH, LEVEL_3) == ACTION_FORCED_COOLING);
      assert(actuator_decide(STATE_TOO_LOW, LEVEL_3) == ACTION_FORCED_HEATING);
      assert(actuator_name(ACTION_NONE) != NULL);
      assert(actuator_name(ACTION_FORCED_COOLING) != NULL);
  }

  static void test_stats(void)
  {
      Stats st;
      stats_init(&st);
      Measurement m1 = { 1000, 20.0 }, m2 = { 1005, 29.0 }, m3 = { 1010, 32.0 };
      stats_update(&st, &m1, LEVEL_NONE, 5);
      stats_update(&st, &m2, LEVEL_2, 5);
      stats_update(&st, &m3, LEVEL_3, 5);
      assert(st.count == 3);
      assert(st.sum == 81.0);
      assert(st.min == 20.0 && st.max == 32.0);
      assert(st.alerts_by_level[2] == 1 && st.alerts_by_level[3] == 1);
      assert(st.alert_seconds == 10);
      assert(st.first_ts == 1000 && st.last_ts == 1010);
  }

  static void test_report_write(void)
  {
      Config cfg;
      config_defaults(&cfg);
      Stats st;
      stats_init(&st);
      assert(report_write("test_report.txt", &cfg, &st) == 0);
      FILE *f = fopen("test_report.txt", "r");
      assert(f != NULL);
      char content[1024] = {0};
      assert(fread(content, 1, sizeof content - 1, f) > 0);
      assert(strstr(content, "Readings: 0") != NULL);
      assert(strstr(content, "Average: 0.00") != NULL);
      fclose(f);
      assert(remove("test_report.txt") == 0);
  }

int main(void)
{
    test_config_defaults();
    test_config_validate();
    test_config_save();
    test_config_load();
    test_config_missing_file();
    test_sensor_fixed();
    test_sensor_random();
    test_decision();
    test_logger_open();
    test_logger_write();
    test_alert_levels();
    test_consecutive_alerts();
    test_actuator();
    test_stats();
    test_report_write();
    printf("All tests passed\n");
    return 0;
}
