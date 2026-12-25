// Copyright 2024 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"

// LED positions on one half. Both halves are numbered alike, from the inside
// out, so these names work for either: RIGHT_LED() gives the right half's LED.
enum led_position {
    // Backplate, not under a key
    LED_BACKPLATE_1,
    LED_BACKPLATE_2,
    LED_BACKPLATE_3,
    LED_BACKPLATE_4,
    LED_BACKPLATE_5,
    LED_BACKPLATE_6,
    // Thumb keys, 1 is the innermost
    LED_THUMB_1,
    LED_THUMB_2,
    LED_THUMB_3,
    LED_THUMB_4,
    LED_THUMB_5,
    // The two keys between the bottom row and the thumb keys
    LED_BETWEEN_INNER,
    LED_BETWEEN_OUTER,
    // Letter rows: the index finger's inner column, one per finger, the outer column
    LED_BOTTOM_INNER,
    LED_BOTTOM_INDEX,
    LED_BOTTOM_MIDDLE,
    LED_BOTTOM_RING,
    LED_BOTTOM_PINKY,
    LED_BOTTOM_OUTER,
    LED_HOME_INNER,
    LED_HOME_INDEX,
    LED_HOME_MIDDLE,
    LED_HOME_RING,
    LED_HOME_PINKY,
    LED_HOME_OUTER,
    LED_TOP_INNER,
    LED_TOP_INDEX,
    LED_TOP_MIDDLE,
    LED_TOP_RING,
    LED_TOP_PINKY,
    LED_TOP_OUTER,
    LED_NUMBER_INNER,
    LED_NUMBER_INDEX,
    LED_NUMBER_MIDDLE,
    LED_NUMBER_RING,
    LED_NUMBER_PINKY,
    LED_NUMBER_OUTER,
    LEDS_PER_HALF,
};

#define RIGHT_LED(position) ((uint8_t)((position) + LEDS_PER_HALF))
#define BOTH_LEDS(position) (position), RIGHT_LED(position)

// RGB configuration types
typedef enum {
    RGB_TYPE_ARRAY,  // Array of LED indices
    RGB_TYPE_SINGLE  // Single LED
} rgb_config_type_t;

// Key group configuration structures
typedef struct {
    uint8_t           hue;
    uint8_t           saturation;
    uint8_t           value;
    rgb_config_type_t type;
    union {
        struct {
            const uint8_t *led_indices;
            uint8_t        led_count;
        } array;
        struct {
            uint8_t led_index;
        } single;
    } data;
} led_rgb_config_t;

// Helper macros for cleaner configuration
// These work by breaking down the nested designated initializers to avoid C parser issues
#define MAKE_RGB_ARRAY_DATA(array_ptr, array_count) .array = {.led_indices = (array_ptr), .led_count = (array_count)}
#define MAKE_RGB_SINGLE_DATA(index) .single = {.led_index = (index)}

#define RGB_CONFIG_ARRAY(h, s, v, array, count)                                                                            \
    {                                                                                                                      \
        .hue = (h), .saturation = (s), .value = (v), .type = RGB_TYPE_ARRAY, .data = { MAKE_RGB_ARRAY_DATA(array, count) } \
    }

#define RGB_CONFIG_SINGLE(h, s, v, led_index)                                                                             \
    {                                                                                                                     \
        .hue = (h), .saturation = (s), .value = (v), .type = RGB_TYPE_SINGLE, .data = { MAKE_RGB_SINGLE_DATA(led_index) } \
    }

typedef struct {
    const led_rgb_config_t *configs;
    uint8_t                 config_count;
} layer_rgb_config_t;

// Function declarations
void set_layer_rgb_by_configs(const layer_rgb_config_t *config);

// External configuration declarations
extern const layer_rgb_config_t mouse_layer_config;
extern const layer_rgb_config_t nav_layer_config;
extern const layer_rgb_config_t symbol_layer_config;
extern const layer_rgb_config_t caps_word_layer_config;
extern const layer_rgb_config_t leader_layer_config;
extern const layer_rgb_config_t sentence_case_layer_config;
extern const layer_rgb_config_t sentence_case_primed_layer_config;
extern const layer_rgb_config_t oneshot_shift_layer_config;
extern const layer_rgb_config_t num_layer_config;
void set_base_rgb(void);
void set_bootloader_rgb(void);
void set_game_rgb(bool extra);
void set_adjust_rgb(bool gaming, bool home_row_mods);
void set_flashy_backplate(void);

// Flashy profile and backplate settings
void     lighting_init(void);
uint16_t lighting_packed(void);
void     lighting_set_packed(uint16_t packed);
bool     lighting_is_flashy(void);
void     lighting_toggle_flashy(void);
void     lighting_next_backplate_mode(void);
void     lighting_next_backplate_hue(void);
void     lighting_next_backplate_brightness(void);
