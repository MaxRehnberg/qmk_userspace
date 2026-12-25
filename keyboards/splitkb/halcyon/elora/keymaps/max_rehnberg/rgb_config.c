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

// clang-format off
static const uint8_t arrow_keys_left[] = {
    LED_TOP_MIDDLE,                                 // up
    LED_HOME_RING, LED_HOME_MIDDLE, LED_HOME_INDEX, // left, down, right
};

static const uint8_t num_pad_left[] = {
    LED_TOP_RING, LED_TOP_MIDDLE, LED_TOP_INDEX,
    LED_HOME_RING, LED_HOME_MIDDLE, LED_HOME_INDEX,
    LED_BOTTOM_RING, LED_BOTTOM_MIDDLE, LED_BOTTOM_INDEX,
    LED_THUMB_4, // 0
};

static const uint8_t num_pad_right[] = {
    RIGHT_LED(LED_TOP_INDEX), RIGHT_LED(LED_TOP_MIDDLE), RIGHT_LED(LED_TOP_RING),
    RIGHT_LED(LED_HOME_INDEX), RIGHT_LED(LED_HOME_MIDDLE), RIGHT_LED(LED_HOME_RING),
    RIGHT_LED(LED_BOTTOM_INDEX), RIGHT_LED(LED_BOTTOM_MIDDLE), RIGHT_LED(LED_BOTTOM_RING),
    RIGHT_LED(LED_THUMB_3), // 0
};

static const uint8_t mouse_accel_keys_right[] = {
    RIGHT_LED(LED_HOME_INDEX), RIGHT_LED(LED_HOME_MIDDLE), RIGHT_LED(LED_HOME_RING),
};

static const uint8_t alpha_keys_both[] = {
    BOTH_LEDS(LED_TOP_INNER), BOTH_LEDS(LED_TOP_INDEX), BOTH_LEDS(LED_TOP_MIDDLE), BOTH_LEDS(LED_TOP_RING), BOTH_LEDS(LED_TOP_PINKY),
    BOTH_LEDS(LED_HOME_INNER), BOTH_LEDS(LED_HOME_INDEX), BOTH_LEDS(LED_HOME_MIDDLE), BOTH_LEDS(LED_HOME_RING), BOTH_LEDS(LED_HOME_PINKY),
    BOTH_LEDS(LED_BOTTOM_INNER), BOTH_LEDS(LED_BOTTOM_INDEX), BOTH_LEDS(LED_BOTTOM_MIDDLE), BOTH_LEDS(LED_BOTTOM_RING), BOTH_LEDS(LED_BOTTOM_PINKY),
};

static const uint8_t backplate_both[] = {
    BOTH_LEDS(LED_BACKPLATE_1), BOTH_LEDS(LED_BACKPLATE_2), BOTH_LEDS(LED_BACKPLATE_3), BOTH_LEDS(LED_BACKPLATE_4), BOTH_LEDS(LED_BACKPLATE_5), BOTH_LEDS(LED_BACKPLATE_6),
};

static const uint8_t oneshot_shift_backplate_both[] = {BOTH_LEDS(LED_BACKPLATE_6)};
static const uint8_t oneshot_shift_keys_both[]      = {BOTH_LEDS(LED_BETWEEN_INNER)};

// Layer lighting: hue, saturation and brightness for a group of LEDs or for one
#define LAYER_RGB(name, ...)                                       \
    static const led_rgb_config_t name##_leds[] = {__VA_ARGS__};   \
    const layer_rgb_config_t name = {name##_leds, ARRAY_SIZE(name##_leds)}

LAYER_RGB(num_layer_config,
    RGB_CONFIG_ARRAY(85, 255, 100, num_pad_left, ARRAY_SIZE(num_pad_left)), // Green number keys
    RGB_CONFIG_ARRAY(85, 255, 100, num_pad_right, ARRAY_SIZE(num_pad_right)),
    RGB_CONFIG_SINGLE(85, 255, 100, LED_THUMB_2)                            // Green S/Num key
);

LAYER_RGB(mouse_layer_config,
    RGB_CONFIG_ARRAY(43, 255, 175, arrow_keys_left, ARRAY_SIZE(arrow_keys_left)),               // Yellow arrow keys
    RGB_CONFIG_ARRAY(85, 255, 175, mouse_accel_keys_right, ARRAY_SIZE(mouse_accel_keys_right)), // Green acceleration keys
    RGB_CONFIG_SINGLE(43, 255, 175, RIGHT_LED(LED_THUMB_2)),                                    // Yellow Space/Mouse key
    RGB_CONFIG_ARRAY(43, 255, 100, backplate_both, ARRAY_SIZE(backplate_both))                  // Yellow backplate
);

LAYER_RGB(nav_layer_config,
    RGB_CONFIG_ARRAY(15, 255, 150, arrow_keys_left, ARRAY_SIZE(arrow_keys_left)), // Orange arrow keys
    RGB_CONFIG_SINGLE(15, 255, 150, RIGHT_LED(LED_THUMB_3)),                      // Orange Tab/Nav key
    RGB_CONFIG_ARRAY(15, 255, 100, backplate_both, ARRAY_SIZE(backplate_both))    // Orange backplate
);

LAYER_RGB(symbol_layer_config,
    RGB_CONFIG_ARRAY(200, 255, 150, alpha_keys_both, ARRAY_SIZE(alpha_keys_both)), // Purple symbol keys
    RGB_CONFIG_SINGLE(200, 255, 150, LED_THUMB_3),                                // Purple Enter/Sym key
    RGB_CONFIG_ARRAY(200, 255, 100, backplate_both, ARRAY_SIZE(backplate_both))    // Purple backplate
);

// Typing helpers light their own key and the backplate next to it, in orange.
LAYER_RGB(caps_word_layer_config,
    RGB_CONFIG_SINGLE(20, 255, 100, LED_BOTTOM_OUTER),
    RGB_CONFIG_SINGLE(20, 255, 100, LED_BACKPLATE_4)
);

LAYER_RGB(oneshot_shift_layer_config,
    RGB_CONFIG_ARRAY(20, 255, 100, oneshot_shift_backplate_both, ARRAY_SIZE(oneshot_shift_backplate_both)),
    RGB_CONFIG_ARRAY(20, 255, 50, oneshot_shift_keys_both, ARRAY_SIZE(oneshot_shift_keys_both))
);

LAYER_RGB(leader_layer_config,
    RGB_CONFIG_SINGLE(20, 255, 100, RIGHT_LED(LED_BETWEEN_OUTER)),
    RGB_CONFIG_SINGLE(20, 255, 50, RIGHT_LED(LED_BACKPLATE_6))
);

LAYER_RGB(sentence_case_layer_config,
    RGB_CONFIG_SINGLE(20, 255, 100, RIGHT_LED(LED_THUMB_5)),
    RGB_CONFIG_SINGLE(20, 255, 50, RIGHT_LED(LED_BACKPLATE_4))
);

// Brighter while the next letter will be capitalised.
LAYER_RGB(sentence_case_primed_layer_config,
    RGB_CONFIG_SINGLE(20, 255, 150, RIGHT_LED(LED_THUMB_5)),
    RGB_CONFIG_SINGLE(20, 255, 100, RIGHT_LED(LED_BACKPLATE_4))
);
// clang-format on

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

#define ADJ_KEY LED_THUMB_5 // The Adjust key itself

// Gaming mode lighting
#define GAME_HUE 0          // red
#define GAME_EXTRA_HUE 128  // cyan, while Extra is held
#define GAME_BRIGHT 150     // W A S D, and Extra's keys
#define GAME_OTHER 25       // the other game keys, in white
#define GAME_FLASH_VALUE 200
#define GAME_FLASH_MS 300
#define GAME_BREATH_PERIOD_MS 10000
#define GAME_BREATH_MIN 50  // low values step visibly, so the dimmest point stays at 50
#define GAME_BREATH_MAX 140

// clang-format off
static const uint8_t game_wasd_keys[] = {
    LED_TOP_MIDDLE,                                 // W
    LED_HOME_RING, LED_HOME_MIDDLE, LED_HOME_INDEX, // A S D
};

// 6-0, the mirrored letters, P, and Extra itself
static const uint8_t game_extra_keys[] = {
    LED_NUMBER_PINKY, LED_NUMBER_RING, LED_NUMBER_MIDDLE, LED_NUMBER_INDEX, LED_NUMBER_INNER,
    LED_TOP_OUTER, LED_TOP_RING, LED_TOP_MIDDLE, LED_TOP_INDEX, LED_TOP_INNER,
    LED_HOME_RING, LED_HOME_MIDDLE, LED_HOME_INDEX, LED_HOME_INNER,
    LED_BOTTOM_RING, LED_BOTTOM_MIDDLE, LED_BOTTOM_INDEX, LED_BOTTOM_INNER,
    LED_THUMB_1,
};

static const uint8_t game_extra_unused[] = {LED_HOME_OUTER, LED_BOTTOM_OUTER}; // G and B do nothing while Extra is held
// clang-format on

static bool led_in(const uint8_t *leds, uint8_t count, uint8_t led) {
    for (uint8_t i = 0; i < count; i++) {
        if (leds[i] == led) {
            return true;
        }
    }
    return false;
}

static bool is_backplate_led(uint8_t led) {
    return led < LED_THUMB_1 || (led >= RIGHT_LED(LED_BACKPLATE_1) && led < RIGHT_LED(LED_THUMB_1));
}

// Resting colour of a key LED in gaming mode.
static hsv_t game_key_hsv(uint8_t led, bool extra) {
    const hsv_t off = {0, 0, 0};

    // The right half is only for chat, and Adjust is a way out, not a game key.
    if (led >= LEDS_PER_HALF || led == ADJ_KEY) {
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
#define ADJ_FLASHY LED_TOP_MIDDLE
#define ADJ_GALLIUM LED_HOME_MIDDLE
#define ADJ_GAMING LED_BOTTOM_MIDDLE
#define ADJ_BP_MODE LED_TOP_INDEX
#define ADJ_BP_HUE LED_HOME_INDEX
#define ADJ_BP_BRI LED_BOTTOM_INDEX
#define ADJ_BOOT_LEFT LED_TOP_OUTER
#define ADJ_BOOT_RIGHT RIGHT_LED(LED_TOP_OUTER)
#define ADJ_POWER RIGHT_LED(LED_NUMBER_OUTER)
#define ADJ_HOME_ROW_MODS RIGHT_LED(LED_THUMB_2) // Space
#define ADJ_CG_SWAP RIGHT_LED(LED_THUMB_3)
#define ADJ_RGB_TOGGLE RIGHT_LED(LED_HOME_INNER)
#define ADJ_SAT_UP RIGHT_LED(LED_HOME_INDEX)
#define ADJ_HUE_UP RIGHT_LED(LED_HOME_MIDDLE)
#define ADJ_VAL_UP RIGHT_LED(LED_HOME_RING)
#define ADJ_EFFECT_NEXT RIGHT_LED(LED_HOME_PINKY)
#define ADJ_SAT_DOWN RIGHT_LED(LED_BOTTOM_INDEX)
#define ADJ_HUE_DOWN RIGHT_LED(LED_BOTTOM_MIDDLE)
#define ADJ_VAL_DOWN RIGHT_LED(LED_BOTTOM_RING)
#define ADJ_EFFECT_PREV RIGHT_LED(LED_BOTTOM_PINKY)

#define ADJ_ON 150 // active profile and normal keys
#define ADJ_OFF 40 // inactive profiles

void set_adjust_rgb(bool gaming, bool home_row_mods) {
    const hsv_t effect = rgb_matrix_get_hsv();

    for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
        if (!is_backplate_led(led)) {
            set_led_hsv(led, (hsv_t){0, 0, 0});
        }
    }

    set_led_hsv(ADJ_KEY, (hsv_t){0, 255, ADJ_ON});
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
        }
    }
}
