# MediNow backend (ESP32-S3 N16R8)

Controller firmware for the MediNow dispenser hardware. It runs on a separate **ESP32-S3 N16R8** DevKit and handles:

- 2 × **28BYJ-48** stepper motors on **ULN2003** driver boards (one motor per product channel)
- 1 × **DHT11 or DHT22** temperature and humidity sensor for the medicine storage
- 1 × on-board RGB status LED

The kiosk screen (Waveshare ESP32-S3-Touch-LCD-7B, the `MediNow_7B` sketch) sends dispense requests over **UART**. The backend turns the motors and reports progress, results and temperature/humidity. The same commands can be typed into the USB Serial Monitor for bench testing.

```
backend/
  MediNow_Backend/     Arduino sketch for the N16R8 (open MediNow_Backend.ino)
    MediNow_Backend.ino  setup/loop and status LED
    config.h             pins, motor settings, product -> motor map, storage limits
    dispenser.*          stepper job queue
    env_sensor.*         DHT11 / DHT22
    link.*               command protocol (USB Serial Monitor + UART1)
  display_side/        drop-in files for the 7B display sketch (see its README)
    medinow_link.h/.cpp
    README.md
```

## GPIO pin assignment

### Backend (ESP32-S3 N16R8 DevKit)

| GPIO | Name in `config.h` | Function | Connects to |
|---|---|---|---|
| 4 | `M1_IN1` | Motor 1 coil | ULN2003 #1 **IN1** |
| 5 | `M1_IN2` | Motor 1 coil | ULN2003 #1 **IN2** |
| 6 | `M1_IN3` | Motor 1 coil | ULN2003 #1 **IN3** |
| 7 | `M1_IN4` | Motor 1 coil | ULN2003 #1 **IN4** |
| 8 | `DHT_PIN` | DHT data | Sensor **S** (data) |
| 9 | `M2_IN1` | Motor 2 coil | ULN2003 #2 **IN1** |
| 10 | `M2_IN2` | Motor 2 coil | ULN2003 #2 **IN2** |
| 11 | `M2_IN3` | Motor 2 coil | ULN2003 #2 **IN3** |
| 12 | `M2_IN4` | Motor 2 coil | ULN2003 #2 **IN4** |
| 17 | `LINK_RX_PIN` | UART1 RX | 7B display **TX** (GPIO 43) |
| 18 | `LINK_TX_PIN` | UART1 TX | 7B display **RX** (GPIO 44) |
| 48 | `STATUS_LED_PIN` | On-board RGB LED | (GPIO 38 on DevKitC-1 v1.1; `-1` disables) |
| 3V3 | | Sensor power | Sensor **+** |
| 5 V (external) | | Motor power | Both ULN2003 **+** |
| GND | | Common ground | Sensor **−**, ULN2003 boards, 5 V supply, 7B display GND |

Wire IN1..IN4 straight to the pins in order. The firmware handles the IN1, IN3, IN2, IN4 order the 28BYJ-48 needs in half-step mode.

### Display (Waveshare ESP32-S3-Touch-LCD-7B)

| GPIO | Name in `medinow_link.cpp` | Function | Connects to |
|---|---|---|---|
| 43 | `LINK_TX_PIN` | UART1 TX | Backend GPIO **17** (RX) |
| 44 | `LINK_RX_PIN` | UART1 RX | Backend GPIO **18** (TX) |
| GND | | Common ground | Backend GND |

Check the pin labels against the Waveshare wiki and change the two defines if your header differs. GPIO 43/44 are free only when **USB CDC On Boot = Enabled** in the display sketch.

### Pins to avoid on the N16R8

| GPIO | Reason |
|---|---|
| 0, 3, 45, 46 | strapping pins |
| 19, 20 | native USB |
| 26 – 37 | flash and octal PSRAM |
| 43, 44 | UART0 / USB-UART bridge (uploads and boot messages) |

The display link uses GPIO 17/18 (UART1) instead of the **TX/RX pins beside GND** (UART0, GPIO 43/44), so uploading and debugging never collide with the display.

Unused pins that look suitable for more motors: 1, 2, 13, 14, 15, 16, 21, 47. Check them against your board's pinout before wiring.

### Power

- Feed the ULN2003 boards **5 V from a separate supply** (each 28BYJ-48 draws about 240 mA). Don't use the 3V3 pin. The DevKit's 5V pin is fine for a quick bench test only.
- **Join all grounds**: 5 V supply, N16R8, ULN2003 boards, sensor and the 7B display.
- The DHT sensor runs on 3.3 V. If you use a bare sensor rather than a 3-pin module, add a 10 kΩ pull-up from data to 3.3 V.
- TX and RX cross over: backend TX → display RX, backend RX ← display TX.

## Sensor type

`DHT_TYPE` in `config.h` is currently **`DHT11`** (blue housing). For a white **DHT22 / AM2302** change it to `DHT22`. The protocol and log messages are the same for both.

## Arduino IDE setup

1. Boards Manager: **esp32 by Espressif Systems**, version 3.x (2.x also works for the status LED).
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

## Product to motor map

| Product no. (UI) | Product | Motor | Status |
|---|---|---|---|
| 0 | Paracetamol | 1 | fitted |
| 1 | Ibuprofen | 2 | fitted |
| 2 | Vitamin C | none | answers `ERR 2 NO_MOTOR` |
| 3 | Sterile gauze | none | answers `ERR 3 NO_MOTOR` |

Edit `PRODUCT_MOTOR` in `config.h` to change this (`-1` = no motor).

## Bench test (no display needed)

Type these into the Serial Monitor:

| Type | Expect |
|---|---|
| `PING` | `PONG` |
| `DISPENSE 0 2` | `ACK 0 2`. Motor 1 turns once → `PROGRESS 0 1 2`, turns again → `PROGRESS 0 2 2`, `DONE 0 2`, `IDLE` |
| `DISPENSE 1 1` | Motor 2 turns once → `PROGRESS 1 1 1`, `DONE 1 1`, `IDLE` |
| `DISPENSE 2 1` | `ERR 2 NO_MOTOR` (Vitamin C has no motor yet) |
| `JOG 1 -512` | `ACK JOG 1 -512`. Motor 1 turns back 512 half-steps → `DONE JOG 1 -512`, `IDLE` |
| `STOP` | Stops at once. Every unfinished job → `ERR <p> STOPPED` (`ERR JOG <m> STOPPED` for a jog), then `IDLE` |
| `ENV?` | `ENV 24.6 58.2` (°C, %RH) |
| `STATUS?` | `STATUS <busy 0/1> <jobs queued> <°C> <%RH>` |
| `HELP` | command list (USB Serial Monitor only) |

## Settings to tune (`config.h`)

- `STEPS_PER_ITEM`: steps for one item to drop. The default 4096 is one full output-shaft turn. Use `JOG <motor> <steps>` to find the right value for your spiral or wheel.
- `MOTOR_DIR_INVERT`: set a motor to `true` if it turns the wrong way.
- `MOTOR_MAX_SPEED` / `MOTOR_ACCEL`: 700 steps/s is about 10 rpm. Above about 1000 the 28BYJ-48 starts to skip.
- `ITEM_PAUSE_MS`: rest between two items of the same job (300 ms).
- `PRODUCT_MOTOR`: see the product map above. When you add motors, raise `MOTOR_COUNT`, add the pins in `config.h` and the `AccelStepper` entry in `dispenser.cpp`, and update this map and the GPIO table.
- `MAX_QTY_PER_JOB` (99, same as the UI keypad) and `JOB_QUEUE_LEN` (8 queued jobs).
- `DHT_TYPE`, `DHT_READ_MS` (2.5 s), `ENV_REPORT_MS` (5 s), `ENV_FAIL_LIMIT` (3 failed reads before `ERR ENV SENSOR`).
- `TEMP_MAX_C` / `HUM_MAX_PCT`: storage limits (30 °C, 65 %RH). Above them each report is followed by `WARN ENV`.
- `LINK_BAUD` (115200) and `LINK_LINE_MAX` (64 characters per command line).

## Protocol

UART1 at 115200 8N1, plain text, one command per line ending in `\n`. Commands are not case-sensitive. Every reply also goes to the USB Serial Monitor.

**Display → backend**

| Command | Meaning |
|---|---|
| `PING` | link check |
| `DISPENSE <product> <qty>` | queue a dispense (product 0–3, qty 1–99) |
| `JOG <motor> <steps>` | raw move of motor 1 or 2 (negative = backwards), for calibration |
| `STOP` | stop and empty the queue |
| `ENV?` | send the latest temperature/humidity now |
| `STATUS?` | busy flag, queue length, temperature, humidity |
| `HELP` | command list (printed on the USB Serial Monitor only) |

**Backend → display**

| Message | Meaning |
|---|---|
| `READY` | backend has booted |
| `PONG` | reply to PING |
| `ACK <p> <q>` | job accepted and queued |
| `PROGRESS <p> <done> <q>` | one more item released |
| `DONE <p> <q>` | job finished (**final reply**) |
| `ERR <p> <code>` | job failed (**final reply**). Codes: `NO_MOTOR`, `BAD_ARGS`, `QUEUE_FULL`, `TIMEOUT`, `STOPPED` |
| `IDLE` | queue empty, all motors off |
| `ACK JOG <m> <steps>` | jog accepted |
| `DONE JOG <m> <steps>` | jog finished |
| `ERR JOG <m> <code>` | jog failed (`BAD_ARGS`, `QUEUE_FULL`, `TIMEOUT`, `STOPPED`) |
| `ENV <°C> <%RH>` | every 5 s, and on `ENV?` |
| `WARN ENV <°C> <%RH>` | storage limits exceeded (sent after each `ENV`) |
| `ERR ENV SENSOR` | sensor failed 3 reads in a row (check the wiring); also the reply to `ENV?` while the sensor is faulty |
| `STATUS <busy> <queued> <°C> <%RH>` | reply to `STATUS?` (`NAN NAN` if the sensor is faulty) |
| `ERR UNKNOWN <cmd>` | command not recognised |
| `ERR -1 BAD_ARGS` / `ERR JOG -1 BAD_ARGS` | `DISPENSE` / `JOG` had missing or non-numeric arguments |
| `ERR LINE_TOO_LONG` | command line longer than 63 characters |

Every valid `DISPENSE` gets exactly one final reply, `DONE` or `ERR`. The display counts these to know when the whole cart is finished.

## How it works

- Jobs run **one at a time** in the order received (queue of 8), so only one motor draws current. The coils are switched off after each job, because the 28BYJ-48 heats up if left energised.
- `loop()` never blocks. The sensor is read every 2.5 s, but **not while a motor is turning**, since a DHT read pauses interrupts for about 5 ms and the motor would stutter. Readings outside the sensor's possible range count as failed reads.
- Each item has a timeout (twice the expected move time + 2 s, about 17 s with the default settings). If it runs out, the job ends with `ERR <p> TIMEOUT`.
- Display side: if no message arrives from the backend for 20 s while dispensing, the display sends `STOP` and shows the **Dispensing error** screen. See `display_side/README.md`.
- Status LED: green = ready, blue = dispensing, red = sensor fault or storage limits exceeded.
