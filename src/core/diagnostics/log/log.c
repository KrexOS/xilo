// SPDX-License-Identifier: GPL-3.0-or-later

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/diagnostics/log/log.h"
#include "lib/text/format/format.h"

// STATE -------------------------------------------------------------------------------------------------------------------------------------------|
#define SINK_SIZE 128

// Small CHAR16 buffer so a whole line goes to the firmware in one call
typedef struct {
    CHAR16 buf[SINK_SIZE];
    UINTN len;
} sink_t;

static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *console;

// SINK --------------------------------------------------------------------------------------------------------------------------------------------|
// Sends the buffered text to the console and empties the buffer
static void sink_flush(sink_t *s) {
    if (s->len == 0 || console == NULL) {
        s->len = 0;
        return;
    }

    s->buf[s->len] = 0;
    console->OutputString(console, s->buf);
    s->len = 0;
}

// Format callback, widens to CHAR16 and turns \n into \r\n because UEFI needs both
static void sink_put(char c, void *ctx) {
    sink_t *s = ctx;

    if (s->len + 2 >= SINK_SIZE) {
        sink_flush(s);
    }

    if (c == '\n') {
        s->buf[s->len++] = u'\r';
    }

    s->buf[s->len++] = (CHAR16)(unsigned char)c;
}

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
void log_init(EFI_SYSTEM_TABLE *system_table) {
    console = system_table->ConOut;
}

void log_vwrite(int level, const char *fmt, va_list ap) {
    static const char *const tags[] = {
        "[DEBUG] ", "[INFO ] ", "[WARN ] ", "[ERROR] "
    };

    if (level < XILO_LOG_LEVEL || console == NULL) {
        return;
    }

    sink_t sink = { .len = 0 };

    for (const char *t = tags[level]; *t; t++) {
        sink_put(*t, &sink);
    }

    vformat(sink_put, &sink, fmt, ap);
    sink_put('\n', &sink);
    sink_flush(&sink);
}

// LEVEL HELPERS -------------------------------------------------------------------------------------------------------------------------------------|
void log_debug(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    log_vwrite(LOG_LEVEL_DEBUG, fmt, ap);
    va_end(ap);
}

void log_info(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    log_vwrite(LOG_LEVEL_INFO, fmt, ap);
    va_end(ap);
}

void log_warn(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    log_vwrite(LOG_LEVEL_WARN, fmt, ap);
    va_end(ap);
}

void log_error(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    log_vwrite(LOG_LEVEL_ERROR, fmt, ap);
    va_end(ap);
}
