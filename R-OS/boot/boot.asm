; Multiboot header for GRUB
; Saved as: boot/boot.asm
[bits 32]
section .multiboot
align 4
MB_MAGIC   equ 0x1BADB002
MB_FLAGS   equ 0x00010003
dd MB_MAGIC
dd MB_FLAGS
dd -(MB_MAGIC + MB_FLAGS)

; No actual code needed here - GRUB will load the ELF kernel
