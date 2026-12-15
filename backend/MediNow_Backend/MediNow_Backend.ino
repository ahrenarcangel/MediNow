/*
 * MediNow backend - ESP32-S3 N16R8
 *
 * Drives the dispenser motors (2x 28BYJ-48 + ULN2003) and reads the DHT22.
 * The kiosk screen (Waveshare ESP32-S3-Touch-LCD-7B) sends commands over
 * UART1; the same commands can be typed into the Serial Monitor (115200,
 * "Newline" line ending). Pins and settings: config.h. Protocol: README.md.
 *
 * Libraries: AccelStepper (Mike McCauley), DHT sensor library (Adafruit),
 *            Adafruit Unified Sensor.
 */
#include "config.h"
#include "dispenser.h"
#include "env_sensor.h"
#include "link.h"

static void status_led(uint8_t r, uint8_t g, uint8_t b)
{
#if STATUS_LED_PIN >= 0
    static uint32_t last = 0xFFFFFFFF;
    uint32_t rgb = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
    if (rgb == last) return;          /* only write on change */
    last = rgb;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    rgbLedWrite(STATUS_LED_PIN, r, g, b);
#else
    neopixelWrite(STATUS_LED_PIN, r, g, b);   /* esp32 board package 2.x */
#endif
#else
    (void)r; (void)g; (void)b;
#endif
}

void setup()
{
    link_begin();
    dispenser_begin();
    env_begin();
    delay(200);
    link_send("READY");
}

void loop()
{
    link_update();
    dispenser_update();
    env_update(!dispenser_busy());     /* no DHT reads while a motor turns */

    /* blue = dispensing, red = sensor fault or storage limits exceeded, green = ready */
    if (dispenser_busy())
        status_led(0, 0, 24);
    else if (!env_valid() || env_temp_c() > TEMP_MAX_C || env_humidity() > HUM_MAX_PCT)
        status_led(24, 0, 0);
    else
        status_led(0, 24, 0);
}
