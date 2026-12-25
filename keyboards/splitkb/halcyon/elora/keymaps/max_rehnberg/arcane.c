// Arcane key functionality
#include QMK_KEYBOARD_H
#include "arcane.h"
#include "keymap_swedish.h"
#include "send_string_keycodes.h"

#
// An enhanced version of SEND_STRING: if Caps Word is active, the Shift key is
// held while sending the string. Additionally, the last key is set such that if
// the Repeat Key is pressed next, it produces `repeat_keycode`.
#define MAGIC_STRING(str, repeat_keycode) magic_send_string_P(PSTR(str), (repeat_keycode))

static bool arcane_repeating;
// True while the right Arcane key was the last key pressed.
static bool after_right_arcane;

static void magic_send_string_P(const char *str, uint16_t repeat_keycode) {
    uint8_t saved_mods = 0;

    if (is_caps_word_on()) { // If Caps Word is on, save the mods and hold Shift.
        saved_mods = get_mods();
        register_mods(MOD_BIT(KC_LSFT));
    }

    send_string_with_delay_P(str, TAP_CODE_DELAY); // Send the string.
    set_last_keycode(repeat_keycode);

    // If Caps Word is on, restore the mods.
    if (is_caps_word_on()) {
        set_mods(saved_mods);
    }
}

static void magic_tap_code16(uint16_t keycode, uint16_t repeat_keycode) {
    tap_code16(keycode);
    set_last_keycode(repeat_keycode);
}

// Sends keycode through the normal key pipeline, as if repeated, so Sentence
// Case and Caps Word see it. The key is held for as long as Arcane is.
static void arcane_send(uint16_t keycode, keyrecord_t* record) {
    set_last_keycode(keycode);
    set_last_mods(0);
    arcane_repeating = true;
    repeat_key_invoke(&record->event);
}

void arcane_other_key(keyrecord_t* record) {
    // Keys sent by the Arcane keys themselves arrive as repeats; ignore them.
    if (record->event.pressed && get_repeat_key_count() == 0) {
        after_right_arcane = false;
    }
}

// The letter or symbol the last key typed. Tap-hold keys count as their tap
// key, so Arcane works the same with and without home row mods.
static uint16_t last_typed_keycode(void) {
    return get_tap_keycode(get_last_keycode());
}

static bool handle_arcane_release(keyrecord_t* record) {
    if (record->event.pressed) {
        return false;
    }

    if (arcane_repeating) {
        repeat_key_invoke(&record->event);
        arcane_repeating = false;
    }

    return true;
}

void process_right_arcane(keyrecord_t* record) { // RARCANE definitions
    if (handle_arcane_release(record)) {
        return;
    }

    arcane_repeating   = false;
    after_right_arcane = true;

    const uint16_t keycode = last_typed_keycode();

    switch (keycode) {
        // right side: magic
        case SE_Y: {
            MAGIC_STRING("y", SE_Y);
        } break;
        case SE_O: {
            MAGIC_STRING("a", SE_A);
        } break;
        case SE_U: {
            MAGIC_STRING("e", SE_E);
        } break;
        case SE_EXLM: {
            MAGIC_STRING("!", SE_EXLM);
        } break;

        case SE_K: {
            MAGIC_STRING("y", SE_Y);
        } break;
        case SE_Z: {
            MAGIC_STRING("y", SE_Y);
        } break;
        case SE_H: {
            MAGIC_STRING("y", SE_Y);
        } break;
        case SE_A: {
            MAGIC_STRING("o", SE_O);
        } break;
        case SE_E: {
            MAGIC_STRING("u", SE_U);
        } break;
        case SE_I: {
            MAGIC_STRING("o", SE_O);
        } break;

        case SE_F: {
            MAGIC_STRING("y", SE_Y);
        } break;

        case KC_DOT: {
            magic_tap_code16(SE_SLSH, SE_SLSH);
        } break;
        case SE_SLSH: {
            magic_tap_code16(KC_DOT, KC_DOT);
        } break;

        // Enter after any right-hand Symbols key except the dead acute.
        // Keep this list in step with the right half of the Symbols layer.
        case SE_QUES:
        case SE_RPRN:
        case SE_RBRC:
        case LSA(KC_9): // }
        case SE_DLR:
        case SE_LPRN:
        case SE_LBRC:
        case LSA(KC_8): // {
        case SE_TILD:
        case SE_QUOT:
        case SE_PERC:
        case SE_CIRC:
        case SE_SCLN:
            arcane_send(KC_ENT, record);
            break;

        // Opposite-side and otherwise unhandled keys repeat natively.
        default:
            arcane_repeating = true;
            repeat_key_invoke(&record->event);
            break;
    }
}

void process_left_arcane(keyrecord_t* record) { // LARCANE definitions
    if (handle_arcane_release(record)) {
        return;
    }

    arcane_repeating = false;

    // Space after any right Arcane output avoids a same-thumb bigram.
    if (after_right_arcane) {
        after_right_arcane = false;
        arcane_send(KC_SPC, record);
        return;
    }

    const uint16_t keycode = last_typed_keycode();

    switch (keycode) {
        // left side: magic
        case SE_B: {
            MAGIC_STRING("m", SE_M);
        } break;
        case SE_L: {
            MAGIC_STRING("r", SE_R);
        } break;
        case SE_D: {
            MAGIC_STRING("m", SE_M);
        } break;
        case SE_W: {
            MAGIC_STRING("q", SE_Q);
        } break;
        case SE_V: {
            MAGIC_STRING("v", SE_V);
        } break;

        case SE_N: {
            MAGIC_STRING("b", SE_B);
        } break;
        case SE_R: {
            MAGIC_STRING("l", SE_L);
        } break;
        case SE_T: {
            MAGIC_STRING("m", SE_M);
        } break;
        case SE_C: {
            MAGIC_STRING("c", SE_C);
        } break;
        case SE_G: {
            MAGIC_STRING("j", SE_J);
        } break;

        case SE_X: {
            MAGIC_STRING("x", SE_X);
        } break;
        case SE_Q: {
            MAGIC_STRING("l", SE_L);
        } break;
        case SE_M: {
            MAGIC_STRING("b", SE_B);
        } break;
        case SE_P: {
            MAGIC_STRING("d", SE_D);
        } break;

        case SE_S: {
            MAGIC_STRING("s", SE_S);
        } break;

        // Opposite-side and otherwise unhandled keys repeat natively.
        default:
            arcane_repeating = true;
            repeat_key_invoke(&record->event);
            break;
    }
}
