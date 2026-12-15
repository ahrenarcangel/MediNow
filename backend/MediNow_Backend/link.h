/*
 * Line protocol shared by the USB Serial Monitor and UART1 (the 7B display).
 * Every reply is sent to both ports. See README.md for the command list.
 */
#pragma once

void link_begin(void);
/** Read any waiting bytes and run complete command lines. Call from loop(). */
void link_update(void);
/** Send one line (printf format, no newline needed) to both ports. */
void link_send(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
