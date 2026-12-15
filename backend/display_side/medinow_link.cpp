/*
 * MediNow display <-> backend link (runs on the Waveshare 7B display board).
 *
 * Each DISPENSE line we send gets exactly one final reply from the backend:
 * DONE <p> <q> or ERR <p> <code>. When every line of the cart has its reply,
 * the dispensing screen is closed with ui_dispense_finished(ok).
 */
#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

#include "lvgl_port.h"
#include "medinow_link.h"
#include "src/ui/ui.h"

/* UART to the backend. 7B UART header: check the pin labels against the
 * Waveshare ESP32-S3-Touch-LCD-7B wiki. 43/44 are free when
 * "USB CDC On Boot" is Enabled (Serial then uses the native USB port). */
#define LINK_TX_PIN         43      /* -> backend RX (GPIO 17) */
#define LINK_RX_PIN         44      /* <- backend TX (GPIO 18) */
#define LINK_BAUD           115200
/* No message from the backend for this long while dispensing = failure.
 * One item takes about 8 s with the default settings. */
#define LINK_REPLY_TIMEOUT_MS  20000

static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;
static int      s_outstanding;      /* DISPENSE lines still waiting for DONE/ERR */
static bool     s_failed;
static bool     s_batch;            /* a dispense is running */
static uint32_t s_last_rx_ms;

static volatile bool s_connected;
static bool  s_env_ok;
static float s_temp, s_hum;

static void finish_batch(bool ok)
{
    if (lvgl_port_lock(-1)) {
        ui_dispense_finished(ok);
        lvgl_port_unlock();
    }
    Serial.printf("[link] dispense %s\n", ok ? "finished" : "FAILED");
}

/* Read a whole integer (may be negative); false if s is not one. */
static bool to_int(const char *s, int *out)
{
    if (!s || !*s) return false;
    char *end;
    long v = strtol(s, &end, 10);
    if (*end) return false;
    *out = (int)v;
    return true;
}

static void handle_line(char *line)
{
    char *cmd = strtok(line, " ");
    if (!cmd) return;
    char *a1 = strtok(NULL, " ");
    char *a2 = strtok(NULL, " ");
    int p;
    bool final_reply = false, error = false;

    if (!strcmp(cmd, "READY") || !strcmp(cmd, "PONG")) {
        s_connected = true;
    } else if (!strcmp(cmd, "ENV") && a1 && a2) {
        portENTER_CRITICAL(&s_mux);
        s_temp = strtof(a1, NULL);
        s_hum = strtof(a2, NULL);
        s_env_ok = true;
        portEXIT_CRITICAL(&s_mux);
    } else if (!strcmp(cmd, "ERR") && a1 && !strcmp(a1, "ENV")) {
        portENTER_CRITICAL(&s_mux);
        s_env_ok = false;
        portEXIT_CRITICAL(&s_mux);
    } else if (!strcmp(cmd, "DONE") && to_int(a1, &p) && p >= 0) {
        final_reply = true;
    } else if (!strcmp(cmd, "ERR") && to_int(a1, &p) && p >= 0) {
        final_reply = true;
        error = true;
        Serial.printf("[link] product %d error: %s\n", p, a2 ? a2 : "?");
    }
    /* ACK, PROGRESS, IDLE, WARN, STATUS only count as "still alive". */

    bool done = false, ok = false;
    portENTER_CRITICAL(&s_mux);
    s_last_rx_ms = millis();
    if (s_batch && final_reply) {
        if (error) s_failed = true;
        if (--s_outstanding <= 0) {
            done = true;
            ok = !s_failed;
            s_batch = false;
            s_outstanding = 0;
        }
    }
    portEXIT_CRITICAL(&s_mux);
    if (done) finish_batch(ok);
}

static void check_timeout(void)
{
    bool expired = false;
    portENTER_CRITICAL(&s_mux);
    if (s_batch && millis() - s_last_rx_ms > LINK_REPLY_TIMEOUT_MS) {
        expired = true;
        s_batch = false;
        s_outstanding = 0;
    }
    portEXIT_CRITICAL(&s_mux);
    if (expired) {
        Serial.println("[link] backend did not answer");
        Serial1.print("STOP\n");
        finish_batch(false);
    }
}

static void reader_task(void *arg)
{
    (void)arg;
    char buf[96];
    size_t len = 0;
    for (;;) {
        while (Serial1.available()) {
            char c = (char)Serial1.read();
            if (c == '\r') continue;
            if (c == '\n') {
                buf[len] = '\0';
                if (len) handle_line(buf);
                len = 0;
            } else if (len < sizeof buf - 1) {
                buf[len++] = c;
            }
        }
        check_timeout();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void medinow_link_begin(void)
{
    Serial1.begin(LINK_BAUD, SERIAL_8N1, LINK_RX_PIN, LINK_TX_PIN);
    /* Core 0: the LVGL task runs on core 1. */
    xTaskCreatePinnedToCore(reader_task, "medinow_link", 4096, NULL, 3, NULL, 0);
    Serial1.print("PING\n");
}

void medinow_link_send_dispense(int product, int quantity)
{
    portENTER_CRITICAL(&s_mux);
    if (!s_batch) {             /* first line of a new cart */
        s_batch = true;
        s_failed = false;
        s_outstanding = 0;
    }
    s_outstanding++;
    s_last_rx_ms = millis();
    portEXIT_CRITICAL(&s_mux);

    Serial1.printf("DISPENSE %d %d\n", product, quantity);
}

bool medinow_link_connected(void) { return s_connected; }

bool medinow_link_env(float *temp_c, float *humidity)
{
    portENTER_CRITICAL(&s_mux);
    bool ok = s_env_ok;
    if (ok) {
        *temp_c = s_temp;
        *humidity = s_hum;
    }
    portEXIT_CRITICAL(&s_mux);
    return ok;
}
