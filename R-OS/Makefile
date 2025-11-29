# Makefile - build R-OS
ASM = nasm
CC = gcc
LD = ld

CFLAGS = -m32 -ffreestanding -O2 -Wall -Wextra -Iinclude
LDFLAGS = -mi386pe

BUILD = build
ISO_DIR = iso

KERNEL_ELF = $(BUILD)/kernel.elf
KERNEL_BIN = $(BUILD)/kernel.bin

SOURCES = kernel/main.c kernel/kstdio.c kernel/isr.c kernel/keyboard.c
OBJS = $(patsubst kernel/%.c,$(BUILD)/%.o,$(SOURCES))

.PHONY: all clean iso run

all: $(KERNEL_BIN)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: boot/boot.asm | $(BUILD)
	$(ASM) -f elf32 boot/boot.asm -o $(BUILD)/boot.o

$(BUILD)/%.o: kernel/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c kernel/$*.c -o $@

$(KERNEL_ELF): $(BUILD)/boot.o $(OBJS) linker.ld
	objcopy -O binary $(BUILD)/boot.o $(BUILD)/boot.bin
	objcopy -O binary $(BUILD)/main.o $(BUILD)/main.bin
	objcopy -O binary $(BUILD)/kstdio.o $(BUILD)/kstdio.bin
	objcopy -O binary $(BUILD)/isr.o $(BUILD)/isr.bin
	objcopy -O binary $(BUILD)/keyboard.o $(BUILD)/keyboard.bin
	copy /b "$(BUILD)\boot.bin"+"$(BUILD)\main.bin"+"$(BUILD)\kstdio.bin"+"$(BUILD)\isr.bin"+"$(BUILD)\keyboard.bin" "$(KERNEL_ELF)"

$(KERNEL_BIN): $(KERNEL_ELF)
	copy "$(KERNEL_ELF)" "$(KERNEL_BIN)"

iso: $(KERNEL_BIN)
	if exist $(ISO_DIR) rmdir /S /Q $(ISO_DIR)
	mkdir $(ISO_DIR)\boot\grub
	copy "$(KERNEL_BIN)" "$(ISO_DIR)\boot\kernel.bin"
	copy "grub\grub.cfg" "$(ISO_DIR)\boot\grub\"
	grub-mkrescue -o R-OS.iso $(ISO_DIR) 2>nul || xorriso -as mkisofs -o R-OS.iso -isohybrid-mbr /usr/lib/ISOLINUX/isohdpfx.bin -c boot.catalog -b boot/grub/i386-pc/core.img $(ISO_DIR)

run: iso
	qemu-system-x86_64 -cdrom R-OS.iso -m 512M -no-reboot

clean:
	del /Q /S $(BUILD) $(ISO_DIR) R-OS.iso 2>nul || rmdir /S /Q $(BUILD) $(ISO_DIR) 2>nul || true
