// SPDX-License-Identifier: GPL-3.0-or-later

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stdarg.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/diagnostics/log/log.h"
#include "core/diagnostics/panic/panic.h"

// PANIC -------------------------------------------------------------------------------------------------------------------------------------------|
void panic(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    log_vwrite(LOG_LEVEL_ERROR, fmt, ap);
    va_end(ap);

    log_error("System halted");

    // Interrupts off so nothing can wake the CPU from hlt
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
