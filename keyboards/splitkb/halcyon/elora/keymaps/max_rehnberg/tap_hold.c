// When tap-hold keys count as a tap and when as a hold. The times are in config.h.
#include "gallium_defs.h"

// Keep Flow Tap's normal eligibility rules, but use a shorter window for
// S/Num and a longer one for the Cmd and Alt home row mods. Tab/Nav and
// Hyper/Esc are plain taps within FLOW_TAP_TERM of any key.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record, uint16_t prev_keycode) {
    switch (keycode) {
        case TAB_NAV:
        case HYPR_ESC:
            return FLOW_TAP_TERM;
    }

    if (!is_flow_tap_key(keycode) || !is_flow_tap_key(prev_keycode)) {
        return 0;
    }

    if (keycode == S_NUM) {
        return S_NUM_FLOW_TAP_TERM;
    }

    if (IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & (MOD_LALT | MOD_LGUI))) {
        return STRICT_FLOW_TAP_TERM;
    }

    return FLOW_TAP_TERM;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t* record) {
    return keycode == HYPR_ESC ? HYPR_ESC_TAPPING_TERM : TAPPING_TERM;
}

// These keys switch to their layer or modifier as soon as another key is
// pressed, as long as Chordal Hold allows that key.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t* record) {
    switch (keycode) {
        case ENT_SYM:
        case TAB_NAV:
        case HYPR_ESC:
            return true;
    }
    return false;
}

// True for the right home row keys H, A, E, I and Esc, by matrix position.
static bool is_right_home_row_key(keypos_t key) {
    if (chordal_hold_handedness(key) != 'R') {
        return false;
    }

    switch (keymap_key_to_keycode(L_GALLIUM, key)) {
        case GH_RHM4:
        case GH_RHM3:
        case GH_RHM2:
        case GH_RHM1:
        case HYPR_ESC:
            return true;
    }
    return false;
}

// Chorded hold behavior, overrides default to allow some one-handed chords.
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t* tap_hold_record,
                      uint16_t other_keycode, keyrecord_t* other_record) {
    switch (tap_hold_keycode) {
        // These hold with keys from either hand.
        case ENT_SYM:
        case S_NUM:
        case HYPR_ESC:
            return true;

        // Tab/Nav holds with any left-hand key, where the arrows are, and with
        // the right home row, so the right-hand mods can be held first. Any
        // other right-hand key means Tab.
        case TAB_NAV:
            return chordal_hold_handedness(other_record->event.key) == 'L' ||
                   is_right_home_row_key(other_record->event.key);
    }
    // Otherwise defer to the opposite hands rule.
    return get_chordal_hold_default(tap_hold_record, other_record);
}

// Shift and Ctrl take effect right away, before a tap or hold is certain. Cmd
// and Alt don't, because pressing them alone can already do something.
bool get_speculative_hold(uint16_t keycode, keyrecord_t* record) {
  return (QK_MOD_TAP_GET_MODS(keycode) & (MOD_LALT | MOD_LGUI)) == 0;
}
