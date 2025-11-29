/* linker.ld */
OUTPUT_FORMAT(elf32-i386)
ENTRY(kmain)
SECTIONS
{
  . = 0x00100000; /* load at 1 MiB */
  .multiboot : { *(.multiboot) }
  .text : { *(.text*) }
  .rodata : { *(.rodata*) }
  .data : { *(.data*) }
  .bss : { *(.bss*) *(COMMON) }
}
