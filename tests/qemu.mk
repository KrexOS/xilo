# QEMU ---------------------------------------------------------------------------------------------------------------------------------------------|
QEMU := qemu-system-x86_64
QEMUFLAGS := -machine q35 -m 512M -bios $(OVMF) \
             -drive format=raw,file=fat:rw:$(ESP) -net none -nographic

# TARGETS ------------------------------------------------------------------------------------------------------------------------------------------|
.PHONY: esp run

esp: $(TARGET)
	@rm -rf $(ESP)
	@mkdir -p $(ESP)/EFI/BOOT
	cp $(TARGET) $(ESP)/EFI/BOOT/BOOTX64.EFI
	cp -r tests/esp/. $(ESP)/

run: esp
	$(QEMU) $(QEMUFLAGS)
