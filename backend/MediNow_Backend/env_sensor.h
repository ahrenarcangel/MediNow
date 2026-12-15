/*
 * DHT22 temperature / humidity, read on a timer without blocking loop() for long.
 */
#pragma once

void env_begin(void);
/** Read the sensor when due. Pass allow_read = false while a motor runs:
 *  a DHT22 read stops interrupts for ~5 ms, which would make the stepper stutter. */
void env_update(bool allow_read);
/** Send the latest reading now (reply to ENV?). */
void env_report(void);

bool  env_valid(void);
float env_temp_c(void);
float env_humidity(void);
