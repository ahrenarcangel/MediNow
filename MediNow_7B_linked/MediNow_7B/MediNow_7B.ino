/*
 * MediNow kiosk - Waveshare ESP32-S3-Touch-LCD-7B (1024x600, GT911 touch)
 *
 * Display/touch/LVGL port files (*.cpp / *.h next to this sketch) are copied
 * unchanged from Waveshare's official 16_LVGL_V9_DEMO example (Apache-2.0).
 * The MediNow UI is in src/ (shared with the PC simulator).
 */
#include "lvgl_port.h"
#include "gt911.h"
#include "src/ui/ui.h"
#include "medinow_link.h"                      // add

extern "C" void ui_on_dispense_request(int product, int quantity)
{
    Serial.printf("Dispense request: product=%d quantity=%d\n", product, quantity);
    medinow_link_send_dispense(product, quantity);   // add
}

void setup()
{
    Serial.begin(115200);
    ...                                         // display + ui_init() unchanged
    Serial.println("MediNow UI started");
    medinow_link_begin();                       // add, at the END of setup()
}

/* ---- Hardware hooks called by the UI (they run in the LVGL task) ---- */
extern "C" void ui_on_dispense_request(int product, int quantity)
{
    // Called once for each medicine in the cart when CONFIRM & DISPENSE is pressed.
    Serial.printf("Dispense request: product=%d quantity=%d\n", product, quantity);
    medinow_link_send_dispense(product, quantity);   // backend turns the motor, replies DONE/ERR
    // TODO: start the dispenser here. Hand off to another task / set a flag -
    // don't block, or the screen will freeze while the motor runs.
    // The dispensing screen plays a timed animation; to follow the real motor,
    // see ui_dispense_finished() in src/ui/ui.h.
}

extern "C" void ui_on_admin_access(void)
{
    Serial.println("Admin access tapped");
    // TODO: open the RFID / admin flow.
}

void setup()
{
    Serial.begin(115200);
    medinow_link_begin();

    static esp_lcd_panel_handle_t panel_handle = NULL;
    static esp_lcd_touch_handle_t tp_handle = NULL;

    tp_handle = touch_gt911_init();
    panel_handle = waveshare_esp32_s3_rgb_lcd_init();
    wavesahre_rgb_lcd_bl_on();   // (sic) name from Waveshare's driver

    ESP_ERROR_CHECK(lvgl_port_init(panel_handle, tp_handle));

    if (lvgl_port_lock(-1)) {
        ui_init();
        lvgl_port_unlock();
    }
    Serial.println("MediNow UI started");
}

void loop()
{
    // LVGL runs in its own task (lvgl_port.cpp). To change the UI from here,
    // wrap LVGL calls in lvgl_port_lock(-1) / lvgl_port_unlock().
    delay(1000);
}
