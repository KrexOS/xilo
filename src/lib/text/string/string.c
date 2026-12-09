// SPDX-License-Identifier: GPL-3.0-or-later

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "lib/text/string/string.h"

// STRING HELPERS ----------------------------------------------------------------------------------------------------------------------------------|
// Counts bytes up to the terminating zero
size_t strlen(const char *s) {
    size_t len = 0;

    while (s[len]) {
        len++;
    }

    return len;
}

// Compares two strings, returns the difference at the first mismatch
int strcmp(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}

// Same as strcmp but looks at no more than n bytes
int strncmp(const char *a, const char *b, size_t n) {
    while (n && *a && *a == *b) {
        a++;
        b++;
        n--;
    }

    if (n == 0) {
        return 0;
    }

    return (unsigned char)*a - (unsigned char)*b;
}
