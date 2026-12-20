#include QMK_KEYBOARD_H

#include "leader_config.h"

#include "keymap_swedish.h"
#include "leader.h"
#include "sendstring_swedish.h"
#include "sentence_case.h"
#include "xcase.h"

#include <string.h>

static bool    is_leader_active     = false;
static uint8_t leader_active_synced = 0;

static void toggle_xcase(uint16_t keycode) {
    if (is_xcase_active()) {
        disable_xcase();
    } else {
        enable_xcase_with(keycode);
    }
}

static void send_parent_path(uint8_t levels) {
    for (uint8_t i = 0; i < levels; i++) {
        SEND_STRING("../");
    }
}

bool keymap_leader_is_active(void) {
    return is_leader_active;
}

bool keymap_leader_is_active_synced(void) {
    return leader_active_synced != 0;
}

void keymap_leader_sync_handler(uint8_t in_size, const void *in_data, uint8_t out_size, void *out_data) {
    if (in_size == sizeof(leader_active_synced)) {
        memcpy(&leader_active_synced, in_data, sizeof(leader_active_synced));
    }
}

void leader_start_user(void) {
    is_leader_active     = true;
    leader_active_synced = 1;
}

// Same sequences as the Kyria. None is the start of another, so a sequence
// finishes on its last key instead of waiting for the timeout. P and M start
// the only two-key sequences.
bool leader_add_user(uint16_t keycode) {
    (void)keycode;
    return !(leader_sequence_one_key(KC_P) || leader_sequence_one_key(KC_M));
}

void leader_end_user(void) {
    if (leader_sequence_one_key(SE_AT)) {
        // Clear Sentence Case so a primed sentence doesn't capitalize what follows.
        sentence_case_clear();
        SEND_STRING("max.rehnberg@odevo.com");
    } else if (leader_sequence_two_keys(KC_M, KC_R)) {
        SEND_STRING("Max Rehnberg");
    } else if (leader_sequence_two_keys(KC_P, KC_2)) {
        // ../../
        send_parent_path(2);
    } else if (leader_sequence_two_keys(KC_P, KC_3)) {
        // ../../../
        send_parent_path(3);
    } else if (leader_sequence_one_key(KC_S)) {
        // Snake case
        toggle_xcase(SE_UNDS);
    } else if (leader_sequence_one_key(KC_K)) {
        // Kebab case
        toggle_xcase(SE_MINS);
    } else if (leader_sequence_one_key(KC_C)) {
        // Camel case
        toggle_xcase(KC_LSFT);
    } else if (leader_sequence_one_key(SE_SLSH)) {
        // Path case
        toggle_xcase(SE_SLSH);
    } else if (leader_sequence_one_key(KC_DOT)) {
        // Dot case
        toggle_xcase(SE_DOT);
    } else if (leader_sequence_one_key(KC_E)) {
        // é
        tap_code16(SE_ACUT);
        tap_code(KC_E);
    }

    is_leader_active     = false;
    leader_active_synced = 0;
}
