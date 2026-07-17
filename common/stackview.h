#ifndef STACKVIEW_H
#define STACKVIEW_H

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STACKVIEW_NO_MARK ((const void *)0), NULL, 0, 0
#define STACKVIEW_MARK(address, label, size) \
    ((const void *)(uintptr_t)(address)), (label), (size), 0
#define STACKVIEW_CANARY(address) \
    ((const void *)(uintptr_t)(address)), "CANARY", 8, 1
#define STACKVIEW_FRAME_CANARY \
    ((const void *)((const unsigned char *)__builtin_frame_address(0) - 8))

static uintptr_t stackview_align_down(uintptr_t value) {
    return value & ~(uintptr_t)0x7;
}

static uintptr_t stackview_align_up(uintptr_t value) {
    return (value + 7) & ~(uintptr_t)0x7;
}

static uintptr_t stackview_min(uintptr_t left, uintptr_t right) {
    return left < right ? left : right;
}

static uintptr_t stackview_max(uintptr_t left, uintptr_t right) {
    return left > right ? left : right;
}

static int stackview_overlap(uintptr_t row, uintptr_t item, size_t size) {
    return row < item + size && item < row + 8;
}

static int stackview_read_tls_canary(uintptr_t *value) {
#if defined(__x86_64__)
    __asm__ volatile("movq %%fs:0x28, %0" : "=r"(*value));
    return 1;
#else
    (void)value;
    return 0;
#endif
}

static void stackview_label(int *first, const char *text) {
    if (!*first) {
        fputs(", ", stdout);
    }
    fputs(text, stdout);
    *first = 0;
}

static void stackview_label_buffer(
    int *first,
    uintptr_t row,
    uintptr_t buffer,
    size_t buffer_size
) {
    char label[64];
    size_t start = (size_t)(stackview_max(row, buffer) - buffer);
    size_t end = (size_t)(stackview_min(row + 8, buffer + buffer_size) - buffer - 1);
    snprintf(label, sizeof(label), "buffer[%zu:%zu]", start, end);
    stackview_label(first, label);
}

static void stackview_label_mark(
    int *first,
    uintptr_t mark,
    const char *mark_label,
    int mark_is_canary
) {
    char label[96];

    if (mark_is_canary) {
        uintptr_t actual = 0;
        uintptr_t expected = 0;

        memcpy(&actual, (const void *)mark, sizeof(actual));
        if (stackview_read_tls_canary(&expected)) {
            snprintf(
                label,
                sizeof(label),
                "CANARY [%s fs:0x28]",
                actual == expected ? "OK: matches" : "MODIFIED: differs from"
            );
        } else {
            snprintf(label, sizeof(label), "CANARY");
        }
        stackview_label(first, label);
        return;
    }

    stackview_label(first, mark_label);
}

__attribute__((noinline))
static void stackview_dump(
    const char *title,
    const void *frame_rbp,
    const void *buffer,
    size_t buffer_size,
    const void *mark,
    const char *mark_label,
    size_t mark_size,
    int mark_is_canary
) {
    const char *setting = getenv("STACKVIEW");
    uintptr_t rbp = (uintptr_t)frame_rbp;
    uintptr_t buffer_addr = (uintptr_t)buffer;
    uintptr_t mark_addr = (uintptr_t)mark;
    uintptr_t low = buffer_addr;
    uintptr_t high = rbp + 16;

    if (setting != NULL && strcmp(setting, "0") == 0) {
        return;
    }

    if (mark_size != 0) {
        low = stackview_min(low, mark_addr);
        high = stackview_max(high, mark_addr + mark_size);
    }
    high = stackview_max(high, buffer_addr + buffer_size);
    low = stackview_align_down(low);
    high = stackview_align_up(high);

    printf("\n[stack] %s\n", title);
    puts("High addresses");
    puts("address             value               bytes      annotation");
    puts("------------------  ------------------  ---------  ------------------------");

    if (high < low || high - low > 0x200) {
        puts("[stack] frame is outside the classroom display range");
        return;
    }

    for (uintptr_t address = high - 8; address >= low; address -= 8) {
        unsigned char raw[8];
        char ascii[9];
        uint64_t value = 0;
        int first_label = 1;

        memcpy(raw, (const void *)address, sizeof(raw));
        memcpy(&value, raw, sizeof(value));

        for (size_t index = 0; index < sizeof(raw); index++) {
            ascii[index] = raw[index] >= 32 && raw[index] <= 126 ? (char)raw[index] : '.';
        }
        ascii[8] = '\0';

        printf(
            "0x%016" PRIxPTR "  0x%016" PRIx64 "  %-9s  ",
            address,
            value,
            ascii
        );

        if (stackview_overlap(address, buffer_addr, buffer_size)) {
            stackview_label_buffer(&first_label, address, buffer_addr, buffer_size);
        }

        if (mark_size != 0 && stackview_overlap(address, mark_addr, mark_size)) {
            stackview_label_mark(&first_label, mark_addr, mark_label, mark_is_canary);
        }

        if (stackview_overlap(address, rbp, 8)) {
            stackview_label(&first_label, "saved RBP, <- RBP");
        }

        if (stackview_overlap(address, rbp + 8, 8)) {
            stackview_label(&first_label, "saved return address -> RIP");
        }

        putchar('\n');

        if (address == low) {
            break;
        }
    }

    puts("Low addresses  (stack grows downward)");
    printf("RBP=0x%016" PRIxPTR "  saved RIP slot=0x%016" PRIxPTR "\n\n", rbp, rbp + 8);
}

#endif
