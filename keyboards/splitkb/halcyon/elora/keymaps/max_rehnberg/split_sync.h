#pragma once

#include <stdbool.h>
#include <stdint.h>

// What the typing helpers are doing, for the lighting on both halves.
typedef union {
    uint8_t raw;
    struct {
        bool caps_word : 1;
        bool sentence_case : 1;
        bool sentence_case_primed : 1; // The next letter will be capitalised.
        bool leader : 1;
    };
} typing_status_t;

void            split_sync_init(void);
void            split_sync_task(void);
typing_status_t split_sync_typing_status(void);
