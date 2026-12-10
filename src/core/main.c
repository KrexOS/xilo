// SPDX-License-Identifier: GPL-3.0-or-later

// PROJECT IMPORTS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/config/config.h"
#include "core/filesystem/file.h"
#include "core/firmware/firmware.h"
#include "core/diagnostics/log/log.h"
#include "core/diagnostics/panic/panic.h"

#include "uefi/base/types.h"
#include "uefi/tables/system_table.h"

// ENTRY POINT -------------------------------------------------------------------------------------------------------------------------------------|
#define CONFIG_FILE "/xilo.cfg"

// Called by the firmware, for now it loads the config and the kernel file and then parks the CPU
EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table) {
    log_init(system_table);
    firmware_init(image, system_table);

    log_info("XILO 0.3 starting");

    // Selftest build only, make run SELFTEST=1
    #if XILO_SELFTEST
        panic("selftest: deliberate panic (code %d)", 7);
    #endif

    config_t config;
    config_defaults(&config);

    EFI_STATUS status = config_load(CONFIG_FILE, &config);
    if (EFI_ERROR(status)) {
        log_warn("could not read %s (status 0x%llx), using defaults", CONFIG_FILE, status);
    }

    log_info("kernel path: %s", config.kernel);

    // The buffer stays allocated, the ELF loader at M4 reads from it
    void *kernel;
    UINTN kernel_size;

    status = file_read_all(config.kernel, &kernel, &kernel_size);
    if (EFI_ERROR(status)) {
        panic("could not read kernel %s (status 0x%llx)", config.kernel, status);
    }

    log_info("kernel: %llu bytes at %p", kernel_size, kernel);

    if (kernel_size >= 8) {
        const UINT8 *b = kernel;
        log_info("first bytes: %02x %02x %02x %02x %02x %02x %02x %02x", b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
    }

    // Returning would hand control back to the firmware, so park here
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
