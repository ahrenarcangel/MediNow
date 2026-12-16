/*
 * MediNow display <-> backend link, for the MediNow_7B sketch
 * (Waveshare ESP32-S3-Touch-LCD-7B). Copy medinow_link.h / .cpp next to
 * MediNow_7B.ino. See README.md in this folder.
 */
#pragma once

#include <stdbool.h>

/** Open UART1 to the backend and start the reader task. Call in setup(). */
void medinow_link_begin(void);

/** Send one cart line. Call from ui_on_dispense_request(); never blocks. */
void medinow_link_send_dispense(int product, int quantity);

/** True once the backend has answered (READY or PONG) since boot. */
bool medinow_link_connected(void);

/** Latest DHT22 reading from the backend; false if none yet or the sensor failed. */
bool medinow_link_env(float *temp_c, float *humidity);
