// kernel/isr.c
// Minimal placeholder for future ISR / PIC / IDT code.
// For MVP we rely on polling keyboard (no interrupts required).
// We'll keep this file so the project structure is complete.
// Future: Implement IDT, PIC remap and ISRs here.

#include <stdint.h>

// empty for now
void isr_install(void) {
    // future: initialize IDT/PIC
}
