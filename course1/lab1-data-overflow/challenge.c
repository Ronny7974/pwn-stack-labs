#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../common/stackview.h"

#define CHECKPOINT(name)                                                    \
    __asm__ volatile(".global " #name "\n" #name ":" ::: "memory")

struct lab1_state {
    char name[24];
    uint64_t unlocked;
};

static void print_flag(void) {
    const char *flag = getenv("FLAG");
    puts(flag != NULL ? flag : "FLAG{data_only_overflow}");
}

__attribute__((noinline))
static void vulnerable(void) {
    volatile struct lab1_state state = {{0}, 0};

    puts("Name: ");
    CHECKPOINT(lab1_before_input);
    (void)read(STDIN_FILENO, (void *)state.name, sizeof(state));
    CHECKPOINT(lab1_after_input);
    stackview_dump(
        "Lab 1 after input",
        __builtin_frame_address(0),
        (const void *)(uintptr_t)state.name,
        sizeof(state.name),
        STACKVIEW_MARK(&state.unlocked, "UNLOCKED", sizeof(state.unlocked))
    );

    printf("unlocked = 0x%016lx\n", (unsigned long)state.unlocked);
    if (state.unlocked != 0) {
        print_flag();
    } else {
        puts("Access denied.");
    }
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    vulnerable();
    return 0;
}
