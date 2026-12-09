// SPDX-License-Identifier: GPL-3.0-or-later

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "lib/text/format/format.h"
#include "lib/text/string/string.h"

// EMIT HELPERS ------------------------------------------------------------------------------------------------------------------------------------|
// Prints a number in the given base with optional sign, width and zero padding
static void emit_number(format_put_fn put, void *ctx, unsigned long long value, unsigned base, int negative, int width, int zero) {
    char buf[24];
    int len = 0;

    do {
        buf[len++] = "0123456789abcdef"[value % base];
        value /= base;
    } while (value);

    int total = len + (negative ? 1 : 0);

    if (!zero) {
        while (width > total) {
            put(' ', ctx);
            width--;
        }
    }

    if (negative) {
        put('-', ctx);
    }

    if (zero) {
        while (width > total) {
            put('0', ctx);
            width--;
        }
    }

    while (len) {
        put(buf[--len], ctx);
    }
}

// Prints a string right-aligned to width, a null pointer prints as (null)
static void emit_string(format_put_fn put, void *ctx, const char *s, int width) {
    if (s == NULL) {
        s = "(null)";
    }

    int len = (int)strlen(s);

    while (width > len) {
        put(' ', ctx);
        width--;
    }

    while (*s) {
        put(*s++, ctx);
    }
}

// ARGUMENT READERS --------------------------------------------------------------------------------------------------------------------------------|
// Reads a signed argument, note long is 32-bit on this target and ll is 64-bit
static long long read_signed(va_list *ap, int longs) {
    if (longs == 0) {
        return va_arg(*ap, int);
    }

    if (longs == 1) {
        return va_arg(*ap, long);
    }

    return va_arg(*ap, long long);
}

// Reads an unsigned argument with the same size rules as read_signed
static unsigned long long read_unsigned(va_list *ap, int longs) {
    if (longs == 0) {
        return va_arg(*ap, unsigned int);
    }

    if (longs == 1) {
        return va_arg(*ap, unsigned long);
    }

    return va_arg(*ap, unsigned long long);
}

// FORMATTER ---------------------------------------------------------------------------------------------------------------------------------------|
// Walks the format string and sends the result to put, one character at a time
void vformat(format_put_fn put, void *ctx, const char *fmt, va_list ap) {
    for (; *fmt; fmt++) {
        if (*fmt != '%') {
            put(*fmt, ctx);
            continue;
        }

        fmt++;

        int zero = 0;
        int width = 0;
        int longs = 0;

        if (*fmt == '0') {
            zero = 1;
            fmt++;
        }

        while (*fmt >= '0' && *fmt <= '9') {
            width = width * 10 + (*fmt - '0');
            fmt++;
        }

        while (*fmt == 'l' && longs < 2) {
            longs++;
            fmt++;
        }

        switch (*fmt) {
            case 'c':
                put((char)va_arg(ap, int), ctx);
                break;

            case 's':
                emit_string(put, ctx, va_arg(ap, const char *), width);
                break;

            case 'd': {
                long long v = read_signed(&ap, longs);
                int neg = v < 0;
                unsigned long long mag = neg ? 0ULL - (unsigned long long)v : (unsigned long long)v;
                emit_number(put, ctx, mag, 10, neg, width, zero);
                break;
            }

            case 'u':
                emit_number(put, ctx, read_unsigned(&ap, longs), 10, 0, width, zero);
                break;

            case 'x':
                emit_number(put, ctx, read_unsigned(&ap, longs), 16, 0, width, zero);
                break;

            case 'p':
                put('0', ctx);
                put('x', ctx);
                emit_number(put, ctx, (unsigned long long)va_arg(ap, void *), 16, 0, 16, 1);
                break;

            case '%':
                put('%', ctx);
                break;

            case '\0':
                return;

            default:
                put('%', ctx);
                put(*fmt, ctx);
                break;
        }
    }
}
