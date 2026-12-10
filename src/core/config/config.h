// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_CORE_CONFIG_CONFIG_H
#define XILO_CORE_CONFIG_CONFIG_H

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/base/types.h"

// CONFIG ------------------------------------------------------------------------------------------------------------------------------------------|
#define CONFIG_PATH_MAX 256
#define CONFIG_DEFAULT_KERNEL "/boot/kernel.elf"

// Everything xilo.cfg can set, only the kernel path for now
typedef struct {
    char kernel[CONFIG_PATH_MAX];
} config_t;

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
// Fills the config with built-in defaults
void config_defaults(config_t *config);

// Reads and parses a key=value file on top of the current values, on failure the config is left unchanged
EFI_STATUS config_load(const char *path, config_t *config);

#endif
