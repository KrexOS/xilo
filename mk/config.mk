# TOOLCHAIN ----------------------------------------------------------------------------------------------------------------------------------------|
CC := clang

# PATHS --------------------------------------------------------------------------------------------------------------------------------------------|
BUILD := build
TARGET := $(BUILD)/BOOTX64.EFI

# FLAGS --------------------------------------------------------------------------------------------------------------------------------------------|
CFLAGS  := -target x86_64-unknown-windows -std=c17 -Wall -Wextra \
           -ffreestanding -fshort-wchar -mno-red-zone -fno-stack-protector \
           -MMD -MP -Iinclude -Isrc

LDFLAGS := -target x86_64-unknown-windows -fuse-ld=lld-link -nostdlib \
           -Wl,-subsystem:efi_application -Wl,-entry:efi_main

# BUILD OPTIONS ------------------------------------------------------------------------------------------------------------------------------------|
LOG_LEVEL := 0
SELFTEST := 0
CFLAGS += -DXILO_LOG_LEVEL=$(LOG_LEVEL) -DXILO_SELFTEST=$(SELFTEST)

# SOURCES ------------------------------------------------------------------------------------------------------------------------------------------|
SRCS := $(shell find src -name '*.c')
OBJS := $(SRCS:%.c=$(BUILD)/obj/%.o)
DEPS := $(OBJS:.o=.d)

# QEMU ---------------------------------------------------------------------------------------------------------------------------------------------|
ESP := $(BUILD)/esp
OVMF ?= /usr/share/ovmf/OVMF.fd
