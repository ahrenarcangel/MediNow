#include <Arduino.h>
#include <DHT.h>

#include "config.h"
#include "env_sensor.h"
#include "link.h"

static DHT s_dht(DHT_PIN, DHT_TYPE);

static float    s_temp = NAN, s_hum = NAN;
static uint8_t  s_fails;
static bool     s_fault_sent;
static uint32_t s_last_read, s_last_report;

void env_begin(void)
{
    s_dht.begin();
    /* The first read is allowed 2 s after power-up. */
    s_last_read = millis() - DHT_READ_MS + 2000;
    s_last_report = millis();
}

bool  env_valid(void)    { return !isnan(s_temp) && !isnan(s_hum); }
float env_temp_c(void)   { return s_temp; }
float env_humidity(void) { return s_hum; }

void env_report(void)
{
    if (!env_valid()) {
        link_send("ERR ENV SENSOR");
        return;
    }
    link_send("ENV %.1f %.1f", s_temp, s_hum);
    if (s_temp > TEMP_MAX_C || s_hum > HUM_MAX_PCT)
        link_send("WARN ENV %.1f %.1f", s_temp, s_hum);
}

void env_update(bool allow_read)
{
    uint32_t now = millis();

    if (allow_read && now - s_last_read >= DHT_READ_MS) {
        s_last_read = now;
        float t = s_dht.readTemperature(false /*Celsius*/, true /*force a new read*/);
        float h = s_dht.readHumidity();        /* uses the same read */
        /* A bad read can return garbage instead of NAN: reject values no DHT can report. */
        bool bad = isnan(t) || isnan(h) || t < -40.0f || t > 80.0f || h < 0.0f || h > 100.0f;
        if (bad) {
            if (s_fails < 255) s_fails++;
            if (s_fails >= ENV_FAIL_LIMIT) {
                s_temp = s_hum = NAN;
                if (!s_fault_sent) {
                    link_send("ERR ENV SENSOR");
                    s_fault_sent = true;
                }
            }
        } else {
            s_temp = t;
            s_hum = h;
            s_fails = 0;
            s_fault_sent = false;
        }
    }

    if (now - s_last_report >= ENV_REPORT_MS) {
        s_last_report = now;
        if (env_valid()) env_report();
    }
}
