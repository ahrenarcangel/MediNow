# Connecting the 7B display to the backend

These two files go into the **MediNow_7B** Arduino sketch (Waveshare ESP32-S3-Touch-LCD-7B). They send each cart line to the backend over UART and close the dispensing screen when the backend has finished.

## 1. Copy the files

Copy `medinow_link.h` and `medinow_link.cpp` next to `MediNow_7B.ino`.

## 2. Wire

| 7B display | Backend N16R8 |
|---|---|
| UART TX (`LINK_TX_PIN`, default GPIO 43) | GPIO 17 (RX) |
| UART RX (`LINK_RX_PIN`, default GPIO 44) | GPIO 18 (TX) |
| GND | GND |

Check the 7B's UART header labels against the Waveshare wiki and change `LINK_TX_PIN` / `LINK_RX_PIN` at the top of `medinow_link.cpp` if they differ. GPIO 43/44 are free only when **USB CDC On Boot = Enabled** (the MediNow_7B README already asks for that), because `Serial` then uses the native USB port. The RGB panel uses most other GPIOs.

## 3. Edit `MediNow_7B.ino`

```cpp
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
```

## 4. Let the backend end the dispensing screen

The dispensing screen ends itself after a timed animation. If you leave that in place, the screen and the backend will both call `ui_dispense_finished()`, and the stock would be deducted twice. In `src/ui/screens/scr_dispensing.c`, in `stage_cb()`, remove the `ui_dispense_finished(true);` line from the `default:` case:

```c
        default:
            lv_timer_delete(t);
            s_view.timer = NULL;
            /* ui_dispense_finished(true);  <- removed: the backend now ends this screen */
            break;
```

The animation still plays once, then the screen waits on "Pack released" until the backend reports:
- every line `DONE` → **Dispensing complete** (or **Awaiting synchronization** if "Network offline" was chosen)
- any line `ERR` (e.g. Vitamin C or Sterile gauze, which have no motor yet) → **Dispensing error**, with the cart kept so TRY AGAIN works
- no message from the backend for 20 s → `STOP` is sent and the **Dispensing error** screen opens

Arduino caches `src/`, so close and reopen the sketch after this edit.

## Temperature and humidity

`medinow_link_env(&t, &h)` returns the latest DHT22 reading, which the backend sends every 5 s. You can show it on the screen later, e.g. from an `lv_timer`.
