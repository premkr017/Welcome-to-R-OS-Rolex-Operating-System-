// kernel/keyboard.c
// Simple keyboard polling and line reader.
// NOTE: This uses port I/O (inb). Works in QEMU & real PC in early boot stages.

#include <stdint.h>
#include "kstdio.h"

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

#define KBD_DATA_PORT 0x60
#define KBD_STATUS_PORT 0x64

// Very small scan-code to ASCII map for common keys (partial)
static const char scancode_map[128] = {
    0,  27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
    'a','s','d','f','g','h','j','k','l',';','\'','`', 0,'\\','z','x',
    'c','v','b','n','m',',','.','/', 0, '*', 0, ' ', 0
};

char getch_poll(void) {
    while (1) {
        uint8_t status = inb(KBD_STATUS_PORT);
        if (status & 1) {
            uint8_t sc = inb(KBD_DATA_PORT);
            // ignore release codes (>= 0x80)
            if (sc & 0x80) continue;
            char c = 0;
            if (sc < 128) c = scancode_map[sc];
            return c;
        }
    }
}

// Reads a line into buffer (blocking). Echoes characters.
void read_line(char *buf, int maxlen) {
    int idx = 0;
    while (1) {
        char c = getch_poll();
        if (c == '\r' || c == '\n') {
            kputc('\n');
            buf[idx] = '\0';
            return;
        } else if (c == '\b' || c == 127) {
            if (idx > 0) {
                idx--;
                // move cursor back and erase
                kputc('\b');
                kputc(' ');
                kputc('\b');
            }
        } else if (c) {
            if (idx < maxlen-1) {
                buf[idx++] = c;
                kputc(c);
            }
        }
    }
}
