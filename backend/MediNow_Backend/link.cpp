#include <Arduino.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "dispenser.h"
#include "env_sensor.h"
#include "link.h"

/* Serial = USB Serial Monitor, Serial1 = UART1 to the 7B display. */
typedef struct {
    Stream *port;
    char    buf[LINK_LINE_MAX];
    uint8_t len;
    bool    overflow;
} line_reader_t;

static line_reader_t s_in[2];

void link_send(const char *fmt, ...)
{
    char line[96];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    Serial.println(line);
    Serial1.println(line);
}

/* Parse a whole decimal number; false if empty or not a number. */
static bool parse_long(const char *s, long *out)
{
    if (!s || !*s) return false;
    char *end;
    long v = strtol(s, &end, 10);
    if (*end) return false;
    *out = v;
    return true;
}

static void run_command(char *line)
{
    for (char *p = line; *p; p++) *p = toupper((unsigned char)*p);

    const char *sep = " \t";
    char *cmd = strtok(line, sep);
    if (!cmd) return;
    char *a1 = strtok(NULL, sep);
    char *a2 = strtok(NULL, sep);
    long v1, v2;

    if (!strcmp(cmd, "PING")) {
        link_send("PONG");
    } else if (!strcmp(cmd, "DISPENSE")) {
        if (parse_long(a1, &v1) && parse_long(a2, &v2)) dispenser_request((int)v1, (int)v2);
        else link_send("ERR -1 BAD_ARGS");
    } else if (!strcmp(cmd, "JOG")) {
        if (parse_long(a1, &v1) && parse_long(a2, &v2)) dispenser_jog((int)v1, v2);
        else link_send("ERR JOG -1 BAD_ARGS");
    } else if (!strcmp(cmd, "STOP")) {
        dispenser_stop();
    } else if (!strcmp(cmd, "ENV?")) {
        env_report();
    } else if (!strcmp(cmd, "STATUS?")) {
        if (env_valid())
            link_send("STATUS %d %d %.1f %.1f", dispenser_busy(), dispenser_queued(),
                      env_temp_c(), env_humidity());
        else
            link_send("STATUS %d %d NAN NAN", dispenser_busy(), dispenser_queued());
    } else if (!strcmp(cmd, "HELP")) {
        Serial.println("Commands: PING | DISPENSE <product 0-3> <qty> | JOG <motor 1-2> <steps>"
                       " | STOP | ENV? | STATUS?");
    } else {
        link_send("ERR UNKNOWN %s", cmd);
    }
}

static void poll(line_reader_t *r)
{
    while (r->port->available()) {
        char c = (char)r->port->read();
        if (c == '\r') continue;
        if (c == '\n') {
            if (!r->overflow) {
                r->buf[r->len] = '\0';
                run_command(r->buf);
            } else {
                link_send("ERR LINE_TOO_LONG");
            }
            r->len = 0;
            r->overflow = false;
        } else if (r->len < LINK_LINE_MAX - 1) {
            r->buf[r->len++] = c;
        } else {
            r->overflow = true;
        }
    }
}

void link_begin(void)
{
    Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT && ARDUINO_USB_MODE == 1
    /* USB port (HW CDC): don't stall the motors when no Serial Monitor is open. */
    Serial.setTxTimeoutMs(0);
#endif
    Serial1.begin(LINK_BAUD, SERIAL_8N1, LINK_RX_PIN, LINK_TX_PIN);
    s_in[0].port = &Serial;
    s_in[1].port = &Serial1;
}

void link_update(void)
{
    poll(&s_in[0]);
    poll(&s_in[1]);
}
