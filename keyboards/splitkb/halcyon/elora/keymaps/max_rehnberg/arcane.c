// Arcane keys: type the letter that would be awkward after the last one, or
// repeat the last key.
#include "gallium_defs.h"
#include "arcane.h"

typedef struct {
    uint16_t after; // The last key typed
    uint16_t types; // What Arcane types then, and remembers as the new last key
} arcane_rule_t;

// Any key without a rule is repeated.
static const arcane_rule_t left_rules[] = {
    {SE_B, SE_M},
    {SE_L, SE_R},
    {SE_D, SE_M},
    {SE_W, SE_Q},
    {SE_V, SE_V},

    {SE_N, SE_B},
    {SE_R, SE_L},
    {SE_T, SE_M},
    {SE_C, SE_C},
    {SE_G, SE_J},

    {SE_X, SE_X},
    {SE_Q, SE_L},
    {SE_M, SE_B},
    {SE_P, SE_D},

    {SE_S, SE_S},
};

static const arcane_rule_t right_rules[] = {
    {SE_Z, SE_Y},
    {SE_Y, SE_Y},
    {SE_O, SE_A},
    {SE_U, SE_E},
    {SE_EXLM, SE_EXLM},
    {SE_SLSH, KC_DOT},

    {SE_K, SE_Y},
    {SE_H, SE_Y},
    {SE_A, SE_O},
    {SE_E, SE_U},
    {SE_I, SE_O},

    {SE_F, SE_Y},
    {KC_DOT, SE_SLSH},
};

// Right Arcane is Enter after any right-hand Symbols key except the dead acute.
// Keep this list in step with the right half of the Symbols layer.
static const uint16_t right_symbols[] = {
    SE_QUES, SE_RPRN, SE_RBRC, LSA(KC_9),          // ? ) ] }
    SE_DLR,  SE_LPRN, SE_LBRC, LSA(KC_8), SE_TILD, // $ ( [ { ~
    SE_QUOT, SE_PERC, SE_CIRC, SE_SCLN,            // ' % ^ ;
};

static bool arcane_repeating;
// True while the right Arcane key was the last key pressed.
static bool after_right_arcane;

// The letter or symbol the last key typed. Tap-hold keys count as their tap
// key, so Arcane works the same with and without home row mods.
static uint16_t last_typed_keycode(void) {
    return get_tap_keycode(get_last_keycode());
}

static bool is_right_symbol(uint16_t keycode) {
    for (uint8_t i = 0; i < ARRAY_SIZE(right_symbols); i++) {
        if (right_symbols[i] == keycode) {
            return true;
        }
    }
    return false;
}

// Repeats the last key. It is held for as long as Arcane is.
static void arcane_repeat(keyrecord_t* record) {
    arcane_repeating = true;
    repeat_key_invoke(&record->event);
}

// Sends keycode through the normal key pipeline, as if repeated, so Sentence
// Case and Caps Word see it.
static void arcane_send(uint16_t keycode, keyrecord_t* record) {
    set_last_keycode(keycode);
    set_last_mods(0);
    arcane_repeat(record);
}

static void type_by_rule(const arcane_rule_t* rules, uint8_t count, keyrecord_t* record) {
    const uint16_t last = last_typed_keycode();

    for (uint8_t i = 0; i < count; i++) {
        if (rules[i].after == last) {
            const uint16_t types  = rules[i].types;
            const bool     letter = types >= KC_A && types <= KC_Z;

            tap_code16(letter && is_caps_word_on() ? S(types) : types);
            set_last_keycode(types);
            return;
        }
    }
    arcane_repeat(record);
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

void arcane_other_key(keyrecord_t* record) {
    // Keys sent by the Arcane keys themselves arrive as repeats; ignore them.
    if (record->event.pressed && get_repeat_key_count() == 0) {
        after_right_arcane = false;
    }
}

void process_right_arcane(keyrecord_t* record) {
    if (handle_arcane_release(record)) {
        return;
    }

    arcane_repeating   = false;
    after_right_arcane = true;

    if (is_right_symbol(last_typed_keycode())) {
        arcane_send(KC_ENT, record);
    } else {
        type_by_rule(right_rules, ARRAY_SIZE(right_rules), record);
    }
}

void process_left_arcane(keyrecord_t* record) {
    if (handle_arcane_release(record)) {
        return;
    }

    arcane_repeating = false;

    // Space after any right Arcane output avoids a same-thumb bigram.
    if (after_right_arcane) {
        after_right_arcane = false;
        arcane_send(KC_SPC, record);
    } else {
        type_by_rule(left_rules, ARRAY_SIZE(left_rules), record);
    }
}
