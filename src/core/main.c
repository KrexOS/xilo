// SPDX-License-Identifier: GPL-3.0-or-later

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/diagnostics/log/log.h"
#include "core/diagnostics/panic/panic.h"

#include "uefi/base/types.h"
#include "uefi/tables/system_table.h"

// ENTRY POINT -------------------------------------------------------------------------------------------------------------------------------------|
// Called by the firmware, for now it only exercises logging and then parks the CPU
EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table) {
    (void)image;

    log_init(system_table);

    log_debug("debug line");
    log_info("XILO 0.2 starting");
    log_warn("warning line");
    log_error("error line");

    // Format checks, [%-1d] is a deliberate bad specifier and should print literally
    log_info("char: %c, percent: 100%%, string: %s", 'X', "ok");
    log_info("signed: %d, %d, %lld", 42, -42, -1234567890123LL);
    log_info("unsigned: %u, hex: %x, padded: %08x", 3000000000u, 0xBEEFu, 0xBEEFu);
    log_info("64-bit hex: %llx", 0xDEADBEEFCAFEF00DULL);
    log_info("width: [%5d] [%05d] [%8s]", 42, -42, "hi");
    log_info("pointer: %p", (void *)system_table);

    // Selftest build only, make run SELFTEST=1
    #if XILO_SELFTEST
        panic("selftest: deliberate panic (code %d)", 7);
    #endif

    // Returning would hand control back to the firmware, so park here
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
