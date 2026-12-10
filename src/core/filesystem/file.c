// SPDX-License-Identifier: GPL-3.0-or-later

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/filesystem/file.h"
#include "core/firmware/firmware.h"
#include "uefi/protocols/file_system.h"
#include "uefi/protocols/loaded_image.h"

// CONSTANTS ---------------------------------------------------------------------------------------------------------------------------------------|
#define FILE_PATH_MAX 256
#define FILE_SIZE_MAX (64ULL * 1024 * 1024)

static EFI_GUID loaded_image_guid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
static EFI_GUID file_system_guid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
static EFI_GUID file_info_guid = EFI_FILE_INFO_GUID;

// PATHS -------------------------------------------------------------------------------------------------------------------------------------------|
// Widens an ASCII path to CHAR16 and swaps / for \ because UEFI paths use backslashes
static EFI_STATUS to_uefi_path(const char *path, CHAR16 *out, UINTN max) {
    UINTN i = 0;

    for (; path[i]; i++) {
        if (i + 1 >= max) {
            return EFI_BUFFER_TOO_SMALL;
        }

        out[i] = (path[i] == '/') ? u'\\' : (CHAR16)(unsigned char)path[i];
    }

    out[i] = 0;
    return EFI_SUCCESS;
}

// FILE HELPERS ------------------------------------------------------------------------------------------------------------------------------------|
// Opens the root directory of the volume the loader was started from
static EFI_STATUS open_root(EFI_FILE_PROTOCOL **root) {
    EFI_LOADED_IMAGE_PROTOCOL *image;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *volume;

    EFI_STATUS status = firmware_protocol(firmware_image(), &loaded_image_guid, (void **)&image);
    if (EFI_ERROR(status)) {
        return status;
    }

    status = firmware_protocol(image->DeviceHandle, &file_system_guid, (void **)&volume);
    if (EFI_ERROR(status)) {
        return status;
    }

    return volume->OpenVolume(volume, root);
}

// Asks the firmware for the file size, GetInfo is called twice because the info record has a variable length
static EFI_STATUS get_size(EFI_FILE_PROTOCOL *file, UINT64 *size) {
    UINTN info_size = 0;

    EFI_STATUS status = file->GetInfo(file, &file_info_guid, &info_size, NULL);
    if (status != EFI_BUFFER_TOO_SMALL) {
        return EFI_ERROR(status) ? status : EFI_DEVICE_ERROR;
    }

    EFI_FILE_INFO *info = firmware_alloc(info_size);
    if (info == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    status = file->GetInfo(file, &file_info_guid, &info_size, info);
    if (!EFI_ERROR(status)) {
        *size = info->FileSize;
    }

    firmware_free(info);
    return status;
}

// Reads an open file into a new pool buffer with a zero byte after the data
static EFI_STATUS read_contents(EFI_FILE_PROTOCOL *file, void **buffer, UINTN *size) {
    UINT64 bytes;

    EFI_STATUS status = get_size(file, &bytes);
    if (EFI_ERROR(status)) {
        return status;
    }

    if (bytes > FILE_SIZE_MAX) {
        return EFI_UNSUPPORTED;
    }

    UINTN length = (UINTN)bytes;
    UINT8 *data = firmware_alloc(length + 1);
    if (data == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    UINTN got = length;
    status = file->Read(file, &got, data);
    if (EFI_ERROR(status) || got != length) {
        firmware_free(data);
        return EFI_ERROR(status) ? status : EFI_LOAD_ERROR;
    }

    data[length] = 0;
    *buffer = data;
    *size = length;
    return EFI_SUCCESS;
}

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
EFI_STATUS file_read_all(const char *path, void **buffer, UINTN *size) {
    CHAR16 wide[FILE_PATH_MAX];

    EFI_STATUS status = to_uefi_path(path, wide, FILE_PATH_MAX);
    if (EFI_ERROR(status)) {
        return status;
    }

    EFI_FILE_PROTOCOL *root;
    status = open_root(&root);
    if (EFI_ERROR(status)) {
        return status;
    }

    EFI_FILE_PROTOCOL *file;
    status = root->Open(root, &file, wide, EFI_FILE_MODE_READ, 0);
    root->Close(root);
    if (EFI_ERROR(status)) {
        return status;
    }

    status = read_contents(file, buffer, size);
    file->Close(file);
    return status;
}
