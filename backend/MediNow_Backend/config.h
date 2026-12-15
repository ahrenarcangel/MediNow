/*
 * MediNow backend - all hardware settings in one place.
 * Board: ESP32-S3 N16R8 DevKit (16 MB flash, 8 MB octal PSRAM).
 *
 * Pins to avoid on the N16R8: 0, 3, 45, 46 (strapping), 19, 20 (USB),
 * 26-37 (flash and octal PSRAM), 43, 44 (UART0 / USB-UART bridge).
 */
#pragma once

#include <stdint.h>

/* ------------------------------------------------------------ steppers
 * Two 28BYJ-48 motors, each on a ULN2003 board (IN1..IN4).
 * Power the ULN2003 boards from 5 V (not 3.3 V) and join all grounds. */
#define MOTOR_COUNT        2

#define M1_IN1             4
#define M1_IN2             5
#define M1_IN3             6
#define M1_IN4             7

#define M2_IN1             9
#define M2_IN2             10
#define M2_IN3             11
#define M2_IN4             12

/* 28BYJ-48 in half-step mode: 4096 steps per output-shaft revolution. */
#define STEPS_PER_REV      4096
/* Steps that release one item (one full turn of the spiral or wheel).
 * Tune this with the JOG command, see README. */
#define STEPS_PER_ITEM     4096
#define MOTOR_MAX_SPEED    700.0f    /* steps/s; above ~1000 the 28BYJ-48 skips */
#define MOTOR_ACCEL        400.0f    /* steps/s^2 */
#define ITEM_PAUSE_MS      300       /* rest between two items of the same job */

/* Set to 1 if a motor turns the wrong way. */
static const bool MOTOR_DIR_INVERT[MOTOR_COUNT] = { false, false };

/* --------------------------------------------------- product -> motor map
 * Index = product number used by the UI (0 Paracetamol, 1 Ibuprofen,
 * 2 Vitamin C, 3 Sterile gauze). -1 = no motor fitted yet. */
#define PRODUCT_COUNT      4
static const int8_t PRODUCT_MOTOR[PRODUCT_COUNT] = { 0, 1, -1, -1 };

#define MAX_QTY_PER_JOB    99        /* same limit as the UI keypad */
#define JOB_QUEUE_LEN      8

/* ------------------------------------------------------- DHT11 / DHT22
 * Module pins: S (data) -> GPIO 8, + -> 3.3 V, - -> GND.
 * DHT11 = blue housing, DHT22 (AM2302) = white housing. */
#define DHT_PIN            8
#define DHT_TYPE           DHT11
#define DHT_READ_MS        2500      /* DHT allows one read every 1-2 s */
#define ENV_REPORT_MS      5000      /* send ENV this often */
#define ENV_FAIL_LIMIT     3         /* failed reads in a row before ERR ENV SENSOR */
#define TEMP_MAX_C         30.0f     /* storage limits: above these, WARN ENV */
#define HUM_MAX_PCT        65.0f

/* ------------------------------------------------- link to the 7B display
 * UART1, 115200 8N1. Cross the wires: our TX -> display RX, our RX <- display TX. */
#define LINK_BAUD          115200
#define LINK_RX_PIN        16
#define LINK_TX_PIN        17
#define LINK_LINE_MAX      64

/* ---------------------------------------------------------- status LED
 * On-board RGB LED: GPIO 48 on DevKitC-1 v1.0, GPIO 38 on v1.1.
 * Set STATUS_LED_PIN to -1 to turn it off. */
#define STATUS_LED_PIN     48
