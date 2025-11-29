// kernel/main.c
#include "kstdio.h"

// forward declarations
void isr_install(void);
void read_line(char *buf, int maxlen);

void kprompt(void) {
    kprint("R-OS> ");
}

void handle_command(const char *cmd) {
    // very simple command handling
    if (!cmd || cmd[0] == '\0') return;
    // help
    if (cmd[0]=='h' && cmd[1]=='e' && cmd[2]=='l' && cmd[3]=='p' && cmd[4]=='\0') {
        kprint("Available commands:\n");
        kprint("help    - show this message\n");
        kprint("echo    - echo text (usage: echo hello)\n");
        kprint("clear   - clear the screen\n");
        kprint("about   - about R-OS\n");
        return;
    }
    // echo
    if (cmd[0]=='e' && cmd[1]=='c' && cmd[2]=='h' && cmd[3]=='o' && (cmd[4]==' ' || cmd[4]=='\0')) {
        const char *p = cmd + 4;
        if (*p == ' ') p++;
        if (*p) { kprint(p); kprint("\n"); }
        return;
    }
    // clear
    if (cmd[0]=='c' && cmd[1]=='l' && cmd[2]=='e' && cmd[3]=='a' && cmd[4]=='r' && cmd[5]=='\0') {
        kclear();
        return;
    }
    // about
    if (cmd[0]=='a' && cmd[1]=='b' && cmd[2]=='o' && cmd[3]=='u' && cmd[4]=='t' && cmd[5]=='\0') {
        kprint("R-OS (Ritik OS) - Learning OS\n");
        return;
    }

    kprint("Unknown command. Type 'help'.\n");
}

void kmain(void) {
    // initialize subsystems (placeholders)
    isr_install();

    kclear();
    kprint("Welcome to R-OS (Ritik OS)!\n");
    kprint("Type 'help' for commands.\n\n");

    char line[128];
    while (1) {
        kprompt();
        read_line(line, sizeof(line));
        handle_command(line);
    }

    // never reach
    for(;;) __asm__ volatile("hlt");
}
