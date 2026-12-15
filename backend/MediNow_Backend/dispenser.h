/*
 * Dispenser: a queue of jobs, run one at a time so only one motor draws
 * current. Progress and results are reported with link_send().
 */
#pragma once

#include <stdint.h>

void dispenser_begin(void);
/** Step the active motor. Call as often as possible from loop(). */
void dispenser_update(void);

/** Queue a dispense. Replies ACK, or ERR <p> NO_MOTOR / BAD_ARGS / QUEUE_FULL. */
void dispenser_request(int product, int qty);
/** Queue a raw move of `steps` (negative = backwards) for calibration. */
void dispenser_jog(int motor, long steps);
/** Stop now, empty the queue, coils off. Each dropped job gets ERR <p> STOPPED. */
void dispenser_stop(void);

/** True while a motor is moving or pausing between items. */
bool dispenser_busy(void);
int  dispenser_queued(void);
