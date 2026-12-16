# MediNow_7B (kiosk display)

Touchscreen UI for the MediNow dispenser. It runs on a **Waveshare ESP32-S3-Touch-LCD-7B** and is built with LVGL. The customer picks products and quantities, and the display sends each cart line to the backend controller over UART. The backend turns the motors and reports back, and the display shows the result.

The backend firmware, wiring and serial protocol are documented in [`backend/README.md`](../../backend/README.md).

```
MediNow_7B/
  MediNow_7B.ino        setup/loop, dispense hook into the backend link
  medinow_link.h/.cpp   UART link to the backend (reader task, reply tracking)
  lvgl_port.*           LVGL and display port
  gt911.*               touch controller driver
  src/ui/               LVGL UI (screens, widgets)
```

## How it works

1. The customer builds a cart on the touchscreen (quantity keypad: 1–99).
2. For every cart line the UI calls `ui_on_dispense_request(product, quantity)`, which sends `DISPENSE <product> <qty>` to the backend.
3. The backend answers each line with exactly one final reply, `DONE` or `ERR`. A background task on core 0 reads these replies.
4. When every line has a reply, the display calls `ui_dispense_finished(ok)`:
   - all lines `DONE` → **Dispensing complete** (or **Awaiting synchronization** if "Network offline" was chosen)
   - any line `ERR` → **Dispensing error**, with the cart kept so **TRY AGAIN** works
5. If the backend sends nothing for 20 s while dispensing, the display sends `STOP` and shows the **Dispensing error** screen.

Products without a motor (Vitamin C, Sterile gauze) are answered with `ERR <p> NO_MOTOR`, so they end on the error screen. See the product map in the backend README.

The backend also reports temperature and humidity every 5 s. `medinow_link_env(&t, &h)` returns the latest reading, so you can show it on screen from an `lv_timer`.

## Wiring to the backend

| 7B display | Backend N16R8 |
|---|---|
| UART TX (`LINK_TX_PIN`, GPIO 43) | GPIO 17 (RX) |
| UART RX (`LINK_RX_PIN`, GPIO 44) | GPIO 18 (TX) |
| GND | GND |

TX and RX cross over. Check the UART header labels against the Waveshare wiki and change the two defines at the top of `medinow_link.cpp` if your header differs.

GPIO 43/44 are free only when **USB CDC On Boot = Enabled**, because `Serial` then uses the native USB port. The RGB panel uses most other GPIOs.

## Arduino IDE setup

1. Boards Manager: **esp32 by Espressif Systems**.
2. Libraries: the ones listed in the Waveshare wiki for this board (LVGL and the board support code used by `lvgl_port`).
3. Open `MediNow_7B/MediNow_7B.ino`.
4. Tools menu: select the ESP32-S3 board settings from the Waveshare wiki for the 7B (flash size, PSRAM), and set **USB CDC On Boot = Enabled**.
5. Upload. Open the Serial Monitor at **115200**. You should see `MediNow UI started`, and `[link]` lines when dispensing.

Arduino caches `src/`, so close and reopen the sketch after editing files in that folder.

## Link settings (`medinow_link.cpp`)

| Define | Default | Meaning |
|---|---|---|
| `LINK_TX_PIN` | 43 | UART1 TX, to backend GPIO 17 |
| `LINK_RX_PIN` | 44 | UART1 RX, from backend GPIO 18 |
| `LINK_BAUD` | 115200 | must match the backend |
| `LINK_REPLY_TIMEOUT_MS` | 20000 | silence limit while dispensing before `STOP` and the error screen |

## Link API (`medinow_link.h`)

| Function | Use |
|---|---|
| `medinow_link_begin()` | open UART1 and start the reader task. Call at the end of `setup()` |
| `medinow_link_send_dispense(product, qty)` | send one cart line. Call from `ui_on_dispense_request()`. Never blocks |
| `medinow_link_connected()` | true once the backend has answered (`READY` or `PONG`) since boot |
| `medinow_link_env(&temp_c, &humidity)` | latest reading; false if none yet or the sensor failed |

## Dispensing screen

The dispensing screen plays a timed animation, then waits on "Pack released" until the backend reports. The animation must not finish the dispense by itself. In `src/ui/screens/scr_dispensing.c`, `stage_cb()` has the `ui_dispense_finished(true);` call removed from the `default:` case:

```c
        default:
            lv_timer_delete(t);
            s_view.timer = NULL;
            /* ui_dispense_finished(true);  <- removed: the backend now ends this screen */
            break;
```

If this call is put back, the screen and the backend both finish the dispense and the stock is deducted twice.

## Troubleshooting

| Symptom | Check |
|---|---|
| Dispensing screen waits, then shows the error screen after 20 s | backend not powered, TX/RX not crossed, or no common GND. Open the backend's Serial Monitor and type `PING` |
| `[link] backend did not answer` in the log | same as above |
| `[link] product N error: NO_MOTOR` | that product has no motor yet (see the product map in the backend README) |
| No serial output, or the UART link does not work | **USB CDC On Boot** must be Enabled |
