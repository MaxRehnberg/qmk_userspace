// Copyright 2024 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "rgb_config.h"
#include "color.h"
#include <lib/lib8tion/lib8tion.h>

// Scales a brightness by the RGB brightness setting (Adjust: E up, comma
// down), so it dims all lighting together. At the top setting colours look as
// written here. The Adjust key colours are not dimmed, so they stay findable.
static uint8_t dim(uint8_t value) {
    uint8_t setting = rgb_matrix_get_val();
    if (setting > RGB_MATRIX_MAXIMUM_BRIGHTNESS) {
        setting = RGB_MATRIX_MAXIMUM_BRIGHTNESS;
    }
    return (uint8_t)((uint16_t)value * setting / RGB_MATRIX_MAXIMUM_BRIGHTNESS);
}

// Shared LED Groups

static const uint8_t arrow_keys_left[]        = {LED_ARROW_UP, LED_ARROW_DOWN, LED_ARROW_LEFT, LED_ARROW_RIGHT};
static const uint8_t num_pad_left[]           = {9, 14, 15, 16, 20, 21, 22, 26, 27, 28};
static const uint8_t num_pad_right[]          = {RGB_RIGHT_LED(8), RGB_RIGHT_LED(14), RGB_RIGHT_LED(15), RGB_RIGHT_LED(16), RGB_RIGHT_LED(20), RGB_RIGHT_LED(21), RGB_RIGHT_LED(22), RGB_RIGHT_LED(26), RGB_RIGHT_LED(27), RGB_RIGHT_LED(28)};
static const uint8_t backplate_both[]         = {0, 1, 2, 3, 4, 5, RGB_RIGHT_LED(0), RGB_RIGHT_LED(1), RGB_RIGHT_LED(2), RGB_RIGHT_LED(3), RGB_RIGHT_LED(4), RGB_RIGHT_LED(5)};
static const uint8_t mouse_accel_keys_right[] = {RGB_RIGHT_LED(20), RGB_RIGHT_LED(21), RGB_RIGHT_LED(22)};

static const uint8_t alpha_keys_both[] = {
    13, 14, 15, 16, 17, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, RGB_RIGHT_LED(13), RGB_RIGHT_LED(14), RGB_RIGHT_LED(15), RGB_RIGHT_LED(16), RGB_RIGHT_LED(17), RGB_RIGHT_LED(19), RGB_RIGHT_LED(20), RGB_RIGHT_LED(21), RGB_RIGHT_LED(22), RGB_RIGHT_LED(23), RGB_RIGHT_LED(25), RGB_RIGHT_LED(26), RGB_RIGHT_LED(27), RGB_RIGHT_LED(28), RGB_RIGHT_LED(29),
};

static const uint8_t oneshot_shift_underglow_both[] = {LED_ONESHOT_SHIFT_UNDERGLOW, RGB_RIGHT_LED(LED_ONESHOT_SHIFT_UNDERGLOW)};
static const uint8_t oneshot_shift_thumb_both[]     = {11, RGB_RIGHT_LED(11)};

// Layer Configurations
const layer_rgb_config_t num_layer_config   = {(const led_rgb_config_t[]){RGB_CONFIG_ARRAY(85, 255, 100, num_pad_left, ARRAY_SIZE(num_pad_left)),   // Green numpad keys
                                                                          RGB_CONFIG_ARRAY(85, 255, 100, num_pad_right, ARRAY_SIZE(num_pad_right)), // Green numpad keys
                                                                          RGB_CONFIG_SINGLE(85, 255, 100, LED_THUMB_KEY_1)},                        // S/Num key
                                               3};
const layer_rgb_config_t mouse_layer_config = {(const led_rgb_config_t[]){
                                                   RGB_CONFIG_ARRAY(43, 255, 175, arrow_keys_left, ARRAY_SIZE(arrow_keys_left)),               // Yellow arrow keys
                                                   RGB_CONFIG_ARRAY(85, 255, 175, mouse_accel_keys_right, ARRAY_SIZE(mouse_accel_keys_right)), // Green acceleration keys
                                                   RGB_CONFIG_SINGLE(43, 255, 175, RGB_RIGHT_LED(LED_THUMB_KEY_1)),                            // Yellow Space/Mouse key
                                                   RGB_CONFIG_ARRAY(43, 255, 100, backplate_both, ARRAY_SIZE(backplate_both)),                 // Yellow backplate
                                               },
                                               4};

const layer_rgb_config_t nav_layer_config = {(const led_rgb_config_t[]){
                                                 RGB_CONFIG_ARRAY(15, 255, 150, arrow_keys_left, ARRAY_SIZE(arrow_keys_left)), // Orange arrow keys
                                                 RGB_CONFIG_SINGLE(15, 255, 150, RGB_RIGHT_LED(LED_LAYER_NAV)),                // Orange layer key (single LED)
                                                 RGB_CONFIG_ARRAY(15, 255, 100, backplate_both, ARRAY_SIZE(backplate_both)),   // Orange backplate
                                             },
                                             3};

static const uint8_t sym_key = LED_THUMB_KEY_2; // Enter/Sym on the left thumb

static const led_rgb_config_t symbol_layer_configs[] = {
    RGB_CONFIG_ARRAY(200, 255, 150, alpha_keys_both, ARRAY_SIZE(alpha_keys_both)), // Purple symbol keys
    RGB_CONFIG_SINGLE(200, 255, 150, sym_key),                                     // Purple symbol key
    RGB_CONFIG_ARRAY(200, 255, 100, backplate_both, ARRAY_SIZE(backplate_both))    // Purple backplate
};

const layer_rgb_config_t symbol_layer_config = {symbol_layer_configs, 3};

const layer_rgb_config_t caps_word_layer_config = {(const led_rgb_config_t[]){
                                                       RGB_CONFIG_SINGLE(20, 255, 100, LED_CAPS_WORD),   // Red caps word key
                                                       RGB_CONFIG_SINGLE(20, 255, 100, LED_CW_UNDERGLOW) // Red underglow LED
                                                   },
                                                   2};

const layer_rgb_config_t oneshot_shift_layer_config = {(const led_rgb_config_t[]){RGB_CONFIG_ARRAY(20, 255, 100, oneshot_shift_underglow_both, ARRAY_SIZE(oneshot_shift_underglow_both)), // Red underglow for oneshot shift
                                                                                  RGB_CONFIG_ARRAY(20, 255, 50, oneshot_shift_thumb_both, ARRAY_SIZE(oneshot_shift_thumb_both))},
                                                       2};

const layer_rgb_config_t leader_layer_config = {(const led_rgb_config_t[]){RGB_CONFIG_SINGLE(20, 255, 100, RGB_RIGHT_LED(LED_LEADER)), RGB_CONFIG_SINGLE(20, 255, 50, RGB_RIGHT_LED(LED_LEADER_UNDERGLOW))}, 2};

const layer_rgb_config_t sentence_case_layer_config = {(const led_rgb_config_t[]){RGB_CONFIG_SINGLE(20, 255, 100, RGB_RIGHT_LED(LED_ADJUST)), RGB_CONFIG_SINGLE(20, 255, 50, RGB_RIGHT_LED(LED_CW_UNDERGLOW))}, 2};

const layer_rgb_config_t sentence_case_primed_layer_config = {(const led_rgb_config_t[]){RGB_CONFIG_SINGLE(20, 255, 150, RGB_RIGHT_LED(LED_ADJUST)), RGB_CONFIG_SINGLE(20, 255, 100, RGB_RIGHT_LED(LED_CW_UNDERGLOW))}, 2};

// Regular Gallium: every LED in the RGB colour setting (Adjust: A/. hue,
// H/F saturation). Low saturation gives white.
#define BASE_VALUE 100

void set_base_rgb(void) {
    const hsv_t setting = rgb_matrix_get_hsv();
    const rgb_t rgb     = hsv_to_rgb((hsv_t){setting.h, setting.s, dim(BASE_VALUE)});
    rgb_matrix_set_color_all(rgb.r, rgb.g, rgb.b);
}

// Red before jumping to the bootloader, not dimmed so it always shows.
void set_bootloader_rgb(void) {
    rgb_matrix_set_color_all(100, 0, 0);
}

// Gaming mode lighting
//
// Left-half LED indices: 0-5 backplate, 6-10 thumbs from the inside out
// (Extra, Space, Enter, Alt, Adjust), 11-12 the two inner keys, then rows from
// the inner column outward: 13-18 bottom, 19-24 home, 25-30 top, 31-36 numbers.
#define GAME_HUE 0          // red
#define GAME_EXTRA_HUE 128  // cyan, while Extra is held
#define GAME_BRIGHT 150     // W A S D, and Extra's keys
#define GAME_OTHER 25       // the other game keys, in white
#define GAME_FLASH_VALUE 200
#define GAME_FLASH_MS 300
#define GAME_BREATH_PERIOD_MS 10000
#define GAME_BREATH_MIN 50  // low values step visibly, so the dimmest point stays at 50
#define GAME_BREATH_MAX 140

static const uint8_t game_wasd_keys[]    = {27, 22, 21, 20};
static const uint8_t game_extra_keys[]   = {6, 31, 32, 33, 34, 35, 25, 26, 27, 28, 30, 19, 20, 21, 22, 13, 14, 15, 16}; // 6-0, mirrored letters, P
static const uint8_t game_extra_unused[] = {24, 18}; // G and B do nothing while Extra is held

static bool led_in(const uint8_t *leds, uint8_t count, uint8_t led) {
    for (uint8_t i = 0; i < count; i++) {
        if (leds[i] == led) {
            return true;
        }
    }
    return false;
}

static bool is_backplate_led(uint8_t led) {
    return led < LED_THUMB_KEY_0 || (led >= RGB_RIGHT_LED(0) && led < RGB_RIGHT_LED(LED_THUMB_KEY_0));
}

// Resting colour of a key LED in gaming mode.
static hsv_t game_key_hsv(uint8_t led, bool extra) {
    const hsv_t off = {0, 0, 0};

    // The right half is only for chat, and Adjust is a way out, not a game key.
    if (led >= ELORA_RIGHT_LED_OFFSET || led == LED_ADJUST) {
        return off;
    }
    if (extra) {
        if (led_in(game_extra_keys, ARRAY_SIZE(game_extra_keys), led)) {
            return (hsv_t){GAME_EXTRA_HUE, 255, GAME_BRIGHT};
        }
        if (led_in(game_extra_unused, ARRAY_SIZE(game_extra_unused), led)) {
            return off;
        }
    }
    if (led_in(game_wasd_keys, ARRAY_SIZE(game_wasd_keys), led)) {
        return (hsv_t){GAME_HUE, 255, GAME_BRIGHT};
    }
    return (hsv_t){0, 0, GAME_OTHER};
}

static void set_led_hsv(uint8_t led, hsv_t hsv) {
    rgb_t rgb = hsv_to_rgb(hsv);
    rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
}

static void set_led_hsv_dimmed(uint8_t led, hsv_t hsv) {
    hsv.v = dim(hsv.v);
    set_led_hsv(led, hsv);
}

// Brightness between min and max that breathes once per GAME_BREATH_PERIOD_MS.
// The RGB timer is shared between the halves, so both sides breathe together.
// The 16-bit sine takes a fine-grained phase, so the brightness changes as
// often as the LEDs allow.
static uint8_t breathe(uint8_t min, uint8_t max) {
    const uint16_t phase = (uint16_t)((g_rgb_timer % GAME_BREATH_PERIOD_MS) * 65536 / GAME_BREATH_PERIOD_MS);
    const uint8_t  level = (uint8_t)(((int32_t)sin16(phase) + 32768) >> 8);
    return min + scale8(level, max - min);
}

void set_game_rgb(bool extra) {
    const hsv_t glow = {extra ? GAME_EXTRA_HUE : GAME_HUE, 255, breathe(GAME_BREATH_MIN, GAME_BREATH_MAX)};

    for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
        set_led_hsv_dimmed(led, is_backplate_led(led) ? glow : game_key_hsv(led, extra));
    }

    // Each pressed key flashes white and fades back to its colour.
    for (uint8_t i = 0; i < g_last_hit_tracker.count; i++) {
        const uint16_t tick = g_last_hit_tracker.tick[i];
        const uint8_t  led  = g_last_hit_tracker.index[i];
        if (tick >= GAME_FLASH_MS || is_backplate_led(led)) {
            continue;
        }

        const uint8_t amount = 255 - (uint8_t)((uint32_t)tick * 255 / GAME_FLASH_MS);
        hsv_t         hsv    = game_key_hsv(led, extra);
        hsv.s                = scale8(hsv.s, 255 - amount);
        hsv.v                = hsv.v + scale8(GAME_FLASH_VALUE - hsv.v, amount);
        set_led_hsv_dimmed(led, hsv);
    }
}

// Lighting settings: the flashy profile for Gallium and its backplate.
// Saved in the user EEPROM word and sent to the other half when they change.
#define LIGHTING_FLASHY_BIT 0x0001
#define LIGHTING_MODE_SHIFT 1 // 2 bits
#define LIGHTING_HUE_SHIFT 3  // 4 bits
#define LIGHTING_BRI_SHIFT 7  // 2 bits
#define LIGHTING_VALID_BIT 0x8000
#define BACKPLATE_HUE_STEPS 12

enum backplate_mode { BACKPLATE_BREATHING, BACKPLATE_STEADY, BACKPLATE_FOLLOW, BACKPLATE_OFF, BACKPLATE_MODE_COUNT };

static const uint8_t backplate_levels[] = {40, 80, 120, 160};

static bool    lighting_flashy;
static uint8_t backplate_mode;
static uint8_t backplate_hue_step;
static uint8_t backplate_bri_step = 2;

uint16_t lighting_packed(void) {
    return LIGHTING_VALID_BIT | (lighting_flashy ? LIGHTING_FLASHY_BIT : 0) | (backplate_mode << LIGHTING_MODE_SHIFT) | (backplate_hue_step << LIGHTING_HUE_SHIFT) | (backplate_bri_step << LIGHTING_BRI_SHIFT);
}

void lighting_set_packed(uint16_t packed) {
    if (!(packed & LIGHTING_VALID_BIT)) {
        return; // Nothing saved yet: keep the defaults.
    }
    lighting_flashy    = packed & LIGHTING_FLASHY_BIT;
    backplate_mode     = ((packed >> LIGHTING_MODE_SHIFT) & 0x3) % BACKPLATE_MODE_COUNT;
    backplate_hue_step = ((packed >> LIGHTING_HUE_SHIFT) & 0xF) % BACKPLATE_HUE_STEPS;
    backplate_bri_step = ((packed >> LIGHTING_BRI_SHIFT) & 0x3) % ARRAY_SIZE(backplate_levels);
}

void lighting_init(void) {
    lighting_set_packed((uint16_t)eeconfig_read_user());
}

static void lighting_save(void) {
    eeconfig_update_user(lighting_packed());
}

bool lighting_is_flashy(void) {
    return lighting_flashy;
}

void lighting_toggle_flashy(void) {
    lighting_flashy = !lighting_flashy;
    lighting_save();
}

void lighting_next_backplate_mode(void) {
    backplate_mode = (backplate_mode + 1) % BACKPLATE_MODE_COUNT;
    lighting_save();
}

void lighting_next_backplate_hue(void) {
    backplate_hue_step = (backplate_hue_step + 1) % BACKPLATE_HUE_STEPS;
    lighting_save();
}

void lighting_next_backplate_brightness(void) {
    backplate_bri_step = (backplate_bri_step + 1) % ARRAY_SIZE(backplate_levels);
    lighting_save();
}

static uint8_t backplate_hue(void) {
    return (uint8_t)(backplate_hue_step * 256 / BACKPLATE_HUE_STEPS);
}

// The flashy profile: QMK's selected effect runs on the keys, and the
// backplate follows the backplate settings.
void set_flashy_backplate(void) {
    const uint8_t level = backplate_levels[backplate_bri_step];
    uint8_t       value;

    switch (backplate_mode) {
        case BACKPLATE_BREATHING:
            value = breathe(level * 2 / 5, level);
            break;
        case BACKPLATE_STEADY:
            value = level;
            break;
        case BACKPLATE_FOLLOW:
            return; // Leave the backplate to the effect.
        default:
            value = 0;
            break;
    }

    for (uint8_t i = 0; i < ARRAY_SIZE(backplate_both); i++) {
        set_led_hsv_dimmed(backplate_both[i], (hsv_t){backplate_hue(), 255, value});
    }
}

// Adjust layer: every key lights by what it does, and the colour keys show
// their current setting. Everything else on the keys goes dark.
#define ADJ_FLASHY 27
#define ADJ_GALLIUM 21
#define ADJ_GAMING 15
#define ADJ_BP_MODE 26
#define ADJ_BP_HUE 20
#define ADJ_BP_BRI 14
#define ADJ_BOOT_LEFT 30
#define ADJ_BOOT_RIGHT RGB_RIGHT_LED(30)
#define ADJ_POWER RGB_RIGHT_LED(36)
#define ADJ_HOME_ROW_MODS RGB_RIGHT_LED(LED_THUMB_KEY_1) // Space
#define ADJ_CG_SWAP RGB_RIGHT_LED(LED_THUMB_KEY_2)
#define ADJ_RGB_TOGGLE RGB_RIGHT_LED(19)
#define ADJ_SAT_UP RGB_RIGHT_LED(20)
#define ADJ_HUE_UP RGB_RIGHT_LED(21)
#define ADJ_VAL_UP RGB_RIGHT_LED(22)
#define ADJ_EFFECT_NEXT RGB_RIGHT_LED(23)
#define ADJ_SAT_DOWN RGB_RIGHT_LED(14)
#define ADJ_HUE_DOWN RGB_RIGHT_LED(15)
#define ADJ_VAL_DOWN RGB_RIGHT_LED(16)
#define ADJ_EFFECT_PREV RGB_RIGHT_LED(17)

#define ADJ_ON 150 // active profile and normal keys
#define ADJ_OFF 40 // inactive profiles

void set_adjust_rgb(bool gaming, bool home_row_mods) {
    const hsv_t effect = rgb_matrix_get_hsv();

    for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
        if (!is_backplate_led(led)) {
            set_led_hsv(led, (hsv_t){0, 0, 0});
        }
    }

    set_led_hsv(LED_ADJUST, (hsv_t){0, 255, ADJ_ON});
    set_led_hsv(ADJ_BOOT_LEFT, (hsv_t){0, 255, ADJ_ON});
    set_led_hsv(ADJ_BOOT_RIGHT, (hsv_t){0, 255, ADJ_ON});
    set_led_hsv(ADJ_POWER, (hsv_t){0, 255, 60});
    set_led_hsv(ADJ_CG_SWAP, (hsv_t){170, 255, 100}); // blue

    // Profiles: Flashy magenta, Gallium white, Gaming red; active ones bright.
    set_led_hsv(ADJ_FLASHY, (hsv_t){213, 255, lighting_flashy ? ADJ_ON : ADJ_OFF});
    set_led_hsv(ADJ_GALLIUM, (hsv_t){0, 0, gaming ? ADJ_OFF : ADJ_ON});
    set_led_hsv(ADJ_GAMING, (hsv_t){0, 255, gaming ? ADJ_ON : ADJ_OFF});

    // Home row mods: green while on, red while off.
    set_led_hsv(ADJ_HOME_ROW_MODS, (hsv_t){home_row_mods ? 85 : 0, 255, ADJ_ON});

    // Backplate: mode teal, hue and brightness show the current setting.
    set_led_hsv(ADJ_BP_MODE, (hsv_t){106, 255, 100});
    set_led_hsv(ADJ_BP_HUE, (hsv_t){backplate_hue(), 255, ADJ_ON});
    set_led_hsv(ADJ_BP_BRI, (hsv_t){backplate_hue(), 255, backplate_levels[backplate_bri_step]});

    // Key effect: hue, saturation and brightness show the current setting.
    set_led_hsv(ADJ_RGB_TOGGLE, (hsv_t){85, 255, 100}); // green: the effect is on
    set_led_hsv(ADJ_HUE_UP, (hsv_t){effect.h, 255, ADJ_ON});
    set_led_hsv(ADJ_HUE_DOWN, (hsv_t){effect.h, 255, ADJ_ON});
    set_led_hsv(ADJ_SAT_UP, (hsv_t){effect.h, effect.s, ADJ_ON});
    set_led_hsv(ADJ_SAT_DOWN, (hsv_t){effect.h, effect.s, ADJ_ON});
    set_led_hsv(ADJ_VAL_UP, (hsv_t){0, 0, effect.v > 20 ? effect.v : 20});
    set_led_hsv(ADJ_VAL_DOWN, (hsv_t){0, 0, effect.v > 20 ? effect.v : 20});
    set_led_hsv(ADJ_EFFECT_NEXT, (hsv_t){43, 255, ADJ_ON}); // yellow
    set_led_hsv(ADJ_EFFECT_PREV, (hsv_t){43, 255, ADJ_ON});
}

// RGB utility functions
static void set_rgb_by_key_indices(const uint8_t *indices, uint8_t array_size, rgb_t color) {
    for (uint8_t i = 0; i < array_size; i++) {
        rgb_matrix_set_color(indices[i], color.r, color.g, color.b);
    }
}

// Generic function to apply multiple RGB configs to a layer
void set_layer_rgb_by_configs(const layer_rgb_config_t *config) {
    if (config == NULL || config->configs == NULL) {
        return;
    }

    for (uint8_t i = 0; i < config->config_count; i++) {
        const led_rgb_config_t *current_config = &config->configs[i];

        hsv_t hsv   = {current_config->hue, current_config->saturation, dim(current_config->value)};
        rgb_t color = hsv_to_rgb(hsv);

        switch (current_config->type) {
            case RGB_TYPE_SINGLE:
                // Handle single LED
                rgb_matrix_set_color(current_config->data.single.led_index, color.r, color.g, color.b);
                break;
            case RGB_TYPE_ARRAY:
                // Handle array of LEDs
                set_rgb_by_key_indices(current_config->data.array.led_indices, current_config->data.array.led_count, color);
                break;
            case RGB_TYPE_ALL:
                // Handle all LEDs
                rgb_matrix_set_color_all(color.r, color.g, color.b);
                break;
        }
    }
}
