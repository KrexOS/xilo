// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_CORE_DIAGNOSTICS_PANIC_H
#define XILO_CORE_DIAGNOSTICS_PANIC_H

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
// Logs the message as an error and halts the CPU, never returns
__attribute__((noreturn, format(printf, 1, 2))) void panic(const char *fmt, ...);

#endif
