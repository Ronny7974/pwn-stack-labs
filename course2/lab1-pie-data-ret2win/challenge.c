#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../common/stackview.h"

#define CHECKPOINT(name)                                                    \
    __asm__ volatile(".global " #name "\n" #name ":" ::: "memory")

#define REQUIRED_MAGIC UINT64_C(0x1337c0decafebeef)

int main(void);

struct gate_state {
    char name[24];
    uint64_t magic;
};

__attribute__((noinline, used, force_align_arg_pointer))
void win(void) {
    const char *flag = getenv("FLAG");
    puts(flag != NULL ? flag : "FLAG{pie_base_plus_ret2win}");
    _Exit(0);
}

__attribute__((noinline))
static int gate(void) {
    volatile struct gate_state state = {{0}, 0};

    puts("Stage 1: control the adjacent variable.");
    puts("Gate name (32 bytes): ");
    CHECKPOINT(course2_lab1_before_gate_input);
    (void)read(STDIN_FILENO, (void *)state.name, sizeof(state));
    CHECKPOINT(course2_lab1_after_gate_input);
    stackview_dump(
        "Course 2 Lab 1 after gate input",
        __builtin_frame_address(0),
        (const void *)(uintptr_t)state.name,
        sizeof(state.name),
        STACKVIEW_MARK(&state.magic, "MAGIC", sizeof(state.magic))
    );

    printf("magic = 0x%016" PRIx64 "\n", state.magic);
    if (state.magic != REQUIRED_MAGIC) {
        puts("Gate closed.");
        return 0;
    }

    puts("Gate opened.");
    printf("[gift] main @ %p\n", (void *)&main);
    return 1;
}

__attribute__((noinline))
static void vulnerable(void) {
    char buffer[32] = {0};

    puts("Stage 2: return somewhere useful.");
    puts("Message: ");
    CHECKPOINT(course2_lab1_before_overflow);
    (void)read(STDIN_FILENO, buffer, 96);
    CHECKPOINT(course2_lab1_after_overflow);
    stackview_dump(
        "Course 2 Lab 1 after overflow",
        __builtin_frame_address(0),
        buffer,
        sizeof(buffer),
        STACKVIEW_NO_MARK
    );
    puts("Returning from vulnerable()...");
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    if (gate()) {
        vulnerable();
    }
    return 0;
}
