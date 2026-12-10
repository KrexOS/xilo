// SPDX-License-Identifier: GPL-3.0-or-later

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/config/config.h"
#include "core/filesystem/file.h"
#include "core/firmware/firmware.h"
#include "core/diagnostics/log/log.h"

#include "lib/memory/mem.h"
#include "lib/text/string/string.h"

// DEFAULTS ----------------------------------------------------------------------------------------------------------------------------------------|
void config_defaults(config_t *config) {
    memcpy(config->kernel, CONFIG_DEFAULT_KERNEL, sizeof(CONFIG_DEFAULT_KERNEL));
}

// PARSER ------------------------------------------------------------------------------------------------------------------------------------------|
// Characters that may pad a key or value
static int is_blank(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

// Handles one line of the form key=value, blank lines and # comments are skipped
static void parse_line(const char *start, const char *end, int number, config_t *config) {
    while (start < end && is_blank(*start)) {
        start++;
    }

    while (end > start && is_blank(end[-1])) {
        end--;
    }

    if (start == end || *start == '#') {
        return;
    }

    const char *eq = start;
    while (eq < end && *eq != '=') {
        eq++;
    }

    if (eq == end) {
        log_warn("config line %d: missing '='", number);
        return;
    }

    const char *key_end = eq;
    while (key_end > start && is_blank(key_end[-1])) {
        key_end--;
    }

    const char *value = eq + 1;
    while (value < end && is_blank(*value)) {
        value++;
    }

    size_t key_len = (size_t)(key_end - start);
    size_t value_len = (size_t)(end - value);

    if (key_len == strlen("kernel") && strncmp(start, "kernel", key_len) == 0) {
        if (value_len == 0 || value_len >= CONFIG_PATH_MAX) {
            log_warn("config line %d: bad kernel path", number);
            return;
        }

        memcpy(config->kernel, value, value_len);
        config->kernel[value_len] = 0;
        return;
    }

    log_warn("config line %d: unknown key", number);
}

// Splits the text into lines and parses each one
static void parse_text(const char *text, size_t size, config_t *config) {
    const char *line = text;
    const char *end = text + size;
    int number = 1;

    for (const char *p = text; p <= end; p++) {
        if (p == end || *p == '\n') {
            parse_line(line, p, number, config);
            line = p + 1;
            number++;
        }
    }
}

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
EFI_STATUS config_load(const char *path, config_t *config) {
    void *text;
    UINTN size;

    EFI_STATUS status = file_read_all(path, &text, &size);
    if (EFI_ERROR(status)) {
        return status;
    }

    parse_text(text, size, config);
    firmware_free(text);
    return EFI_SUCCESS;
}
