#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../common/stackview.h"

#define CHECKPOINT(name)                                                    \
    __asm__ volatile(".global " #name "\n" #name ":" ::: "memory")

__attribute__((noinline, used, force_align_arg_pointer))
void win(void) {
    const char *flag = getenv("FLAG");
    puts(flag != NULL ? flag : "FLAG{saved_rip_to_win}");
    _Exit(0);
}

__attribute__((noinline))
static void vulnerable(void) {
    char buffer[32] = {0};

    puts("Message: ");
    CHECKPOINT(lab2_before_input);
    (void)read(STDIN_FILENO, buffer, 96);
    CHECKPOINT(lab2_after_input);
    stackview_dump(
        "Lab 2 after input",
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
    vulnerable();
    return 0;
}
