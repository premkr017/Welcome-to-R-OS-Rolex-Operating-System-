// kernel/kstdio.c
#include <stdint.h>
#include "kstdio.h"

static volatile uint16_t *video = (uint16_t*)0xb8000;
static int cursor = 0;

static void update_cursor() {
    // (optional) leave empty for now
}

void kclear(void) {
    for (int i = 0; i < 80*25; ++i) {
        video[i] = (uint8_t) ' ' | (uint16_t)(0x07 << 8);
    }
    cursor = 0;
    update_cursor();
}

void kputc(char c) {
    if (c == '\n') {
        int row = cursor / 80;
        cursor = (row+1) * 80;
        update_cursor();
        return;
    }
    video[cursor++] = (uint8_t)c | (uint16_t)(0x07 << 8);
    if (cursor >= 80*25) {
        // simple scroll: move everything up one line
        for (int r = 1; r < 25; ++r) {
            for (int c = 0; c < 80; ++c) {
                video[(r-1)*80 + c] = video[r*80 + c];
            }
        }
        // clear last line
        for (int c = 0; c < 80; ++c) {
            video[(24)*80 + c] = (uint8_t) ' ' | (uint16_t)(0x07 << 8);
        }
        cursor = 24*80;
    }
    update_cursor();
}

void kputs(const char *s) {
    while (*s) kputc(*s++);
}

void kprint(const char *s) {
    kputs(s);
}
