// SPDX-License-Identifier: GPL-3.0-or-later

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "lib/memory/mem.h"

// COPY AND FILL -----------------------------------------------------------------------------------------------------------------------------------|
// Uses rep movsb on purpose, a plain C loop could be turned back into a memcpy call
void *memcpy(void *dst, const void *src, size_t n) {
    void *ret = dst;
    __asm__ volatile ("rep movsb" : "+D"(dst), "+S"(src), "+c"(n) : : "memory");
    return ret;
}

// Copies forward when safe, otherwise backward so an overlapping tail is not overwritten
void *memmove(void *dst, const void *src, size_t n) {
    unsigned char *d = dst;
    const unsigned char *s = src;

    if (d == s || n == 0) {
        return dst;
    }

    if (d < s || d >= s + n) {
        return memcpy(dst, src, n);
    }

    d += n - 1;
    s += n - 1;
    __asm__ volatile ("std\n\trep movsb\n\tcld" : "+D"(d), "+S"(s), "+c"(n) : : "memory");
    return dst;
}

// Fills n bytes with the low byte of c
void *memset(void *dst, int c, size_t n) {
    void *ret = dst;
    __asm__ volatile ("rep stosb" : "+D"(dst), "+c"(n) : "a"((unsigned char)c) : "memory");
    return ret;
}

// COMPARE -----------------------------------------------------------------------------------------------------------------------------------------|
// Returns the difference of the first mismatching bytes, or 0 if equal
int memcmp(const void *a, const void *b, size_t n) {
    const unsigned char *x = a;
    const unsigned char *y = b;

    for (size_t i = 0; i < n; i++) {
        if (x[i] != y[i]) {
            return x[i] - y[i];
        }
    }

    return 0;
}
