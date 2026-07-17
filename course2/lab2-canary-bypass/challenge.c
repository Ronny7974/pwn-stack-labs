#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../common/stackview.h"

#define CHECKPOINT(name)                                                    \
    __asm__ volatile(".global " #name "\n" #name ":" ::: "memory")

__attribute__((noinline, used, force_align_arg_pointer))
void win(void) {
    const char *flag = getenv("FLAG");
    puts(flag != NULL ? flag : "FLAG{canary_leak_restore_ret2win}");
    _Exit(0);
}

__attribute__((noinline))
static void vulnerable(void) {
    char buffer[32] = {0};

    puts("Stage 1: send exactly 32 bytes to fill the buffer.");
    CHECKPOINT(course2_lab2_before_leak_input);
    (void)read(STDIN_FILENO, buffer, sizeof(buffer));
    CHECKPOINT(course2_lab2_before_leak);
    stackview_dump(
        "Course 2 Lab 2 after input 1",
        __builtin_frame_address(0),
        buffer,
        sizeof(buffer),
        STACKVIEW_CANARY(STACKVIEW_FRAME_CANARY)
    );

    puts("[leak:48]");
    (void)write(STDOUT_FILENO, buffer, 48);
    puts("\n[/leak]");

    puts("Stage 2: send the overflow payload.");
    CHECKPOINT(course2_lab2_before_overflow);
    (void)read(STDIN_FILENO, buffer, 96);
    CHECKPOINT(course2_lab2_after_overflow);
    stackview_dump(
        "Course 2 Lab 2 after input 2",
        __builtin_frame_address(0),
        buffer,
        sizeof(buffer),
        STACKVIEW_CANARY(STACKVIEW_FRAME_CANARY)
    );
    puts("Returning from vulnerable()...");
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    vulnerable();
    return 0;
}
