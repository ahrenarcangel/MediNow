# MediNow backend (ESP32-S3 N16R8)

Controller firmware for the dispenser hardware. It runs on a separate **ESP32-S3 N16R8** DevKit and handles:

- 2 × **28BYJ-48** stepper motors on **ULN2003** driver boards (one motor per product channel)
- 1 × **DHT22** temperature and humidity sensor for the medicine storage

The kiosk screen (Waveshare ESP32-S3-Touch-LCD-7B, the `MediNow_7B` sketch) sends the dispense requests over **UART**. The backend turns the motors and reports progress, results and temperature/humidity.

```
backend/
  MediNow_Backend/     Arduino sketch for the N16R8 (open MediNow_Backend.ino)
    config.h           pins, motor settings, product → motor map, storage limits
    dispenser.*        stepper job queue
    env_sensor.*       DHT22
    link.*             command protocol (USB Serial Monitor + UART1)
  display_side/        drop-in files for the 7B display sketch (see its README)
```

## Wiring

| N16R8 pin | Connects to |
|---|---|
| GPIO 4, 5, 6, 7 | Motor 1 ULN2003 IN1, IN2, IN3, IN4 |
| GPIO 9, 10, 11, 12 | Motor 2 ULN2003 IN1, IN2, IN3, IN4 |
| GPIO 8 | DHT11 (blue) or DHT22 (white) **S** (data). Set `DHT_TYPE` in config.h |
| 3V3 | DHT22 **+** (VCC) |
| GND | DHT22 **−** (GND) |
| GPIO 16 (RX) | 7B display **TX** |
| GPIO 17 (TX) | 7B display **RX** |
| GND | 7B display GND |
| (optional) GPIO 48 | on-board RGB status LED (GPIO 38 on DevKitC-1 v1.1; change `STATUS_LED_PIN`) |

Power:
- Feed the ULN2003 boards **5 V from a separate supply** (each 28BYJ-48 draws about 240 mA). Don't power them from the 3V3 pin. The DevKit's 5V pin is fine for a quick bench test only.
- **Join all grounds**: 5 V supply, N16R8, ULN2003 boards and the 7B display.
- The DHT22 runs on 3.3 V. If you use a bare sensor rather than a 3-pin module, add a 10 kΩ pull-up from data to 3.3 V.
- TX and RX cross over: backend TX → display RX, backend RX ← display TX.

Use these pins rather than the **TX/RX pins beside GND**. Those are UART0 (GPIO 43/44), which the board's USB-UART "COM" port uses for uploads and boot messages. GPIO 16/17 on UART1 keep the display link separate from uploading and debugging.

## Arduino IDE setup

1. Boards Manager: **esp32 by Espressif Systems**, version 3.x.
2. Library Manager: install
   - **AccelStepper** by Mike McCauley
   - **DHT sensor library** by Adafruit (accept **Adafruit Unified Sensor** when asked)
3. Open `MediNow_Backend/MediNow_Backend.ino`.
4. Tools menu:

| Setting | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| USB CDC On Boot | Enabled if you plug into the **USB** port, Disabled for the **COM** port |
| Partition Scheme | Default 4MB with spiffs is fine (the sketch is small) |

5. Upload. Open the Serial Monitor at **115200** with line ending **Newline**. You should see `READY`, then an `ENV` line every 5 s.

## Bench test (no display needed)

Type these into the Serial Monitor:

| Type | Expect |
|---|---|
| `PING` | `PONG` |
| `DISPENSE 0 2` | `ACK 0 2`. Motor 1 turns once → `PROGRESS 0 1 2`, turns again → `PROGRESS 0 2 2`, `DONE 0 2`, `IDLE` |
| `DISPENSE 1 1` | Motor 2 turns once → `DONE 1 1`, `IDLE` |
| `DISPENSE 2 1` | `ERR 2 NO_MOTOR` (Vitamin C has no motor yet) |
| `JOG 1 -512` | Motor 1 turns back 512 half-steps (for calibration) |
| `STOP` | Stops at once. Every unfinished job → `ERR <p> STOPPED`, then `IDLE` |
| `ENV?` | `ENV 24.6 58.2` (°C, %RH) |
| `STATUS?` | `STATUS <busy 0/1> <jobs queued> <°C> <%RH>` |
| `HELP` | command list |

## Settings to tune (`config.h`)

- `STEPS_PER_ITEM`: steps for one item to drop. The default 4096 is one full output-shaft turn. Use `JOG 1 <steps>` to find the right value for your spiral or wheel.
- `MOTOR_DIR_INVERT`: set a motor to `true` if it turns the wrong way.
- `MOTOR_MAX_SPEED` / `MOTOR_ACCEL`: 700 steps/s is about 10 rpm. Above about 1000 the 28BYJ-48 starts to skip.
- `PRODUCT_MOTOR`: which motor serves each UI product (0 Paracetamol, 1 Ibuprofen, 2 Vitamin C, 3 Sterile gauze). With two motors, products 0 and 1 are fitted and 2 and 3 answer `NO_MOTOR`. When you add motors, raise `MOTOR_COUNT`, add the pins and the `AccelStepper` entry in `dispenser.cpp`, and update this map.
- `TEMP_MAX_C` / `HUM_MAX_PCT`: storage limits (30 °C, 65 %RH). Above them each report is followed by `WARN ENV`.

## Protocol

UART1 at 115200 8N1, plain text, one command per line ending in `\n`. Commands are not case-sensitive. Every reply also goes to the USB Serial Monitor.

**Display → backend**

| Command | Meaning |
|---|---|
| `PING` | link check |
| `DISPENSE <product> <qty>` | queue a dispense (product 0–3, qty 1–99) |
| `JOG <motor> <steps>` | raw move of motor 1 or 2, for calibration |
| `STOP` | stop and empty the queue |
| `ENV?` | send the latest temperature/humidity now |
| `STATUS?` | busy flag, queue length, temperature, humidity |

**Backend → display**

| Message | Meaning |
|---|---|
| `READY` | backend has booted |
| `PONG` | reply to PING |
| `ACK <p> <q>` | job accepted and queued |
| `PROGRESS <p> <done> <q>` | one more item released |
| `DONE <p> <q>` | job finished (**final reply**) |
| `ERR <p> <code>` | job failed (**final reply**). `NO_MOTOR`, `BAD_ARGS`, `QUEUE_FULL`, `TIMEOUT`, `STOPPED` |
| `IDLE` | queue empty, all motors off |
| `ENV <°C> <%RH>` | every 5 s, and on `ENV?` |
| `WARN ENV <°C> <%RH>` | storage limits exceeded |
| `ERR ENV SENSOR` | DHT22 failed 3 reads in a row (check the wiring) |
| `STATUS <busy> <queued> <°C> <%RH>` | reply to `STATUS?` |
| `ERR UNKNOWN <cmd>` | command not recognised |

Every `DISPENSE` gets exactly one final reply, `DONE` or `ERR`. The display counts these to know when the whole cart is finished.

## How it works

- Jobs run **one at a time** in the order received (queue of 8), so only one motor draws current. The coils are switched off after each job, because the 28BYJ-48 heats up if left energised.
- `loop()` never blocks. The DHT22 is read every 2.5 s, but **not while a motor is turning**, since a DHT read pauses interrupts for about 5 ms and the motor would stutter.
- Each item has a timeout (twice the expected move time + 2 s). If it runs out, the job ends with `ERR <p> TIMEOUT`.
- Status LED: green = ready, blue = dispensing, red = sensor fault or storage limits exceeded.
