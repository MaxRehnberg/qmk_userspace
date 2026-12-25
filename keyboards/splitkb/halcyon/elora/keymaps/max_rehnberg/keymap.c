// Copyright 2024 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "keycodes.h"
#include QMK_KEYBOARD_H
#include "keymap_swedish.h"
#include "gallium_defs.h"
#include "rgb_config.h"
#include "app_switcher.h"
#include "arcane.h"
#include "leader.h"
#include "leader_config.h"
#include "sentence_case.h"
#include "transactions.h"
#include "split_util.h"
#include "ploopy.h"
#include <string.h>

static uint8_t sentence_case_on_synced     = 0;
static uint8_t sentence_case_primed_synced = 0;

#define PREFIX LCMD(KC_SPC)
#define BKSLSH LSA(KC_7)
#define PERC LSFT(KC_5)
// Aliases for readability
#define G_EXTRA MO(L_GAME_EXTRA)

#define ADJUST MO(L_ADJUST)
#define OSFT OSM(MOD_LSFT) // One-shot Shift

#define HYPR_ESC MT(MOD_LCTL | MOD_LALT | MOD_LSFT | MOD_LGUI, KC_ESC)
#define BSPC_MEH KC_BSPC // MT(MOD_LCTL | MOD_LALT | MOD_LSFT, KC_BSPC) // Meh or Backspace

#define CW_WIN SGUI(KC_GRV)
#define CCW_WIN LGUI(KC_GRV)

// Mac shortcuts
#define UNDO LCMD(KC_Z)
#define REDO LSG(KC_Z) // Left Shift + GUI (Cmd) + Z
#define CUT LCMD(KC_X)
#define COPY LCMD(KC_C)
#define PASTE LCMD(KC_V)

// Macros
enum custom_keycodes { MS_DBL = SAFE_RANGE, APP_KNB, APP_CW, APP_CCW, LEAD, LARCANE, RARCANE, POSS, GALLIUM, GAMING, HM_TOGG, FLASHY, BP_MODE, BP_HUE, BP_BRI };
#define SCASE SENTENCE_CASE_TOGGLE                      // Alias for built-in Sentence Case toggle
#define SFTLLCK LSFT_T(KC_0)                            // Locks layer on tap, shift on hold. KC_0 is arbitrary placeholder
#define MEH_LD MT(MOD_LCTL | MOD_LALT | MOD_LSFT, LEAD) // Meh or Leader

// The base layers are kept in QMK's default layer state, which it also sends to
// the other half. Gallium is always there; these two go on top of it.
#define PLAIN_BIT ((layer_state_t)1 << L_PLAIN)
#define GAME_BIT ((layer_state_t)1 << L_GAME)

static bool is_gaming(void) {
    return default_layer_state & GAME_BIT;
}

static bool home_row_mods_on(void) {
    return !(default_layer_state & PLAIN_BIT);
}

enum combo_events {
    ARNG_COMBO,
    ADIA_COMBO,
    ODIA_COMBO,
    ALT_BSPC_COMBO,
};

const uint16_t PROGMEM arng_combo[]     = {GH_RHM3, SE_O, COMBO_END};   // Å
const uint16_t PROGMEM adia_combo[]     = {GH_RHM2, SE_U, COMBO_END};   // Ä
const uint16_t PROGMEM odia_combo[]     = {GH_RHM3, MSE_DOT, COMBO_END}; // Ö
const uint16_t PROGMEM alt_bspc_combo[] = {GH_RHM2, KC_BSPC, COMBO_END};

combo_t key_combos[] = {
    [ARNG_COMBO]     = COMBO(arng_combo, SE_ARNG),
    [ADIA_COMBO]     = COMBO(adia_combo, SE_ADIA),
    [ODIA_COMBO]     = COMBO(odia_combo, SE_ODIA),
    [ALT_BSPC_COMBO] = COMBO_ACTION(alt_bspc_combo),
};

uint16_t get_combo_term(uint16_t combo_index, combo_t* combo) {
    (void)combo;
    // Cover E's full tap-hold window; after it expires E naturally becomes Alt.
    return combo_index == ALT_BSPC_COMBO ? TAPPING_TERM : COMBO_TERM;
}

// The Plain layer uses Gallium's combos.
uint8_t combo_ref_from_layer(uint8_t layer) {
    return layer == L_PLAIN ? L_GALLIUM : layer;
}

// E and Backspace is Alt+Backspace only while E doubles as Alt. Without home
// row mods it would hold back every E until the combo's time runs out.
bool combo_should_trigger(uint16_t combo_index, combo_t* combo,
                          uint16_t keycode, keyrecord_t* record) {
    return combo_index != ALT_BSPC_COMBO || home_row_mods_on();
}

bool get_combo_must_press_in_order(uint16_t combo_index, combo_t* combo) {
    (void)combo;
    return combo_index == ALT_BSPC_COMBO;
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (combo_index != ALT_BSPC_COMBO) {
        return;
    }

    if (pressed) {
        register_code(KC_LALT);
        tap_code(KC_BSPC);
    } else {
        unregister_code(KC_LALT);
    }
}

bool process_combo_key_repress(uint16_t combo_index, combo_t* combo,
                               uint8_t key_index, uint16_t keycode) {
    (void)combo;
    (void)key_index;

    if (combo_index == ALT_BSPC_COMBO && keycode == KC_BSPC) {
        tap_code(KC_BSPC);
        return true;
    }

    return false;
}

bool process_combo_key_release(uint16_t combo_index, combo_t* combo,
                               uint8_t key_index, uint16_t keycode) {
    (void)combo;
    (void)key_index;

    // If E is released first, release Alt without waiting for Backspace.
    return combo_index == ALT_BSPC_COMBO && keycode == GH_RHM2;
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
 * Base Layer: Gallium
 *
 * ,-------------------------------------------.                               ,-------------------------------------------.
 * |   F1   |  F2  |  F3  |  F4  |  F5  |  F6  |                               |  F7  |  F8  |  F9  |  F10 |  F11 |   F12  |
 * |--------+------+------+------+------+------|                               |------+------+------+------+------+--------|
 * |    \   |   B  |   L  |   D  |   W  |   V  |                               |   Z  |   Y  |   O  |   U  |   !  |   /    |
 * |--------+------+------+------+------+------|                               |------+------+------+------+------+--------|
 * |Hypr/Esc|   N/ |   R/ |   T/ |   C/ |   G  |                               |   K  |   H/ |   A/ |   E/ |   I/ |Hypr/Esc|
 * |        | LCTL | LALT | LSHFT|  LGUI|      |                               |      | RGUI | RSFT | RALT | RCTL |        |
 * |--------+------+------+------+------+------+--------------.  ,--------------+-----+------+------+------+------+--------|
 * |CapsWord|   X  |   Q  |   M  |   P/ |   J  | BSPC |OS(SFT)|  |OS(SFT)|Leader|  :  |   F/ |   ./ |   ,  |   -  |  DEL   |
 * |        |      |      |      |  SYM |      |      |       |  |       |/MEH  |     |  NAV | MOUSE|      |      |        |
 * `----------------------+------+------+------+------+-------|  |------+------+------+------+------+----------------------'
 *                        |Adjust|PREFIX|Enter/|  S/  | LArc  |  | RArc  |Space/| TAB/ |PREFIX|Sentence |
 *                        |      |      | SYM  | NUM  |       |  |       |MOUSE | NAV  |      |Case     |
 *                        `-----------------------------------'  `-------------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |AppSel| ____ | _____ | ____ | ____ |                                              | ____ | ____ | _____ | ____ | ____ |
 * |/Mute |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_GALLIUM] = LAYOUT_elora_hlc(
     KC_F1   , KC_F2  , KC_F3  ,  KC_F4  , KC_F5 , KC_F6  ,                                       KC_F7  ,  KC_F8  , KC_F9  , KC_F10 , KC_F11 , KC_F12 ,
     BKSLSH  , SE_B   ,  SE_L  ,  SE_D   , SE_W  , SE_V   ,                                       SE_Z   ,  SE_Y   , SE_O   , SE_U   , SE_EXLM, SE_SLSH ,
     HYPR_ESC, GH_LHM1,GH_LHM2,  GH_LHM3, GH_LHM4, KC_G   ,                                       SE_K   ,  GH_RHM4, GH_RHM3, GH_RHM2, GH_RHM1, HYPR_ESC,
     CW_TOGG , SE_X ,  SE_Q   ,  SE_M   , SYM_P  , SE_J   , BSPC_MEH, OSFT,      OSFT   , MEH_LD,SE_COLN,  NAV_F  , MSE_DOT, KC_COMM, SE_MINS,  KC_DEL  ,
                                 ADJUST , PREFIX , ENT_SYM, S_NUM   , LARCANE,   RARCANE, SPC_MS , TAB_NAV,  PREFIX , SCASE  ,
     APP_KNB, KC_NO,  KC_NO, KC_NO, KC_NO,                                                          KC_NO  , KC_NO, KC_NO, KC_NO, KC_NO
    ),

/*
 * Plain Layer: Gallium's home row letters without mods
 *
 * On top of Gallium while the home row mods are off (Adjust + right Space).
 * Every other key is Gallium's.
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |   N  |   R  |   T  |   C  |      |                              |      |   H  |   A  |   E  |   I  |        |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * |        |      |      |      |      |      |      |      |  |      |      |      |      |      |      |      |        |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |      |      |      |      |  |      |      |      |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_PLAIN] = LAYOUT_elora_hlc(
     _______, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, _______,
     _______, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, _______,
     _______, SE_N   , SE_R   , SE_T   , SE_C   , _______,                                       _______, SE_H   , SE_A   , SE_E   , SE_I   , _______,
     _______, _______, _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______, _______, _______,
                                _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______,
     _______, _______, _______, _______, _______,                                                    _______, _______, _______, _______, _______
    ),

/*
 * Gaming Layer: QWERTY, chosen from the Adjust layer
 *
 * The left-hand letters sit one column toward the middle, so W A S D are under
 * the ring, middle and index fingers and the pinky column holds Tab, Shift and
 * Ctrl. There are no tap-hold keys apart from Adjust.
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |  Esc   |   1  |   2  |   3  |   4  |   5  |                              |   6  |   7  |   8  |   9  |   0  |   +    |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |   T    | Tab  |   Q  |   W  |   E  |   R  |                              |   Y  |   U  |   I  |   O  |   P  |   Å    |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |   G    |Shift |   A  |   S  |   D  |   F  |                              |   H  |   J  |   K  |   L  |   Ö  |   Ä    |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * |   B    | Ctrl |   Z  |   X  |   C  |   V  | Bspc |Shift |  |Shift |      |   N  |   M  |   ,  |   .  |   -  |  Del   |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |Adjust| Alt  |Enter |Space |Extra |  | Bspc |Space |Enter | Opt  | Cmd  |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |AppSel| ____ | _____ | ____ | ____ |                                              | ____ | ____ | _____ | ____ | ____ |
 * |/Mute |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_GAME] = LAYOUT_elora_hlc(
     KC_ESC , KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                                       KC_6   , KC_7   , KC_8   , KC_9   , KC_0   , SE_PLUS,
     KC_T   , KC_TAB , KC_Q   , KC_W   , KC_E   , KC_R   ,                                       KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   , SE_ARNG,
     KC_G   , KC_LSFT, KC_A   , KC_S   , KC_D   , KC_F   ,                                       KC_H   , KC_J   , KC_K   , KC_L   , SE_ODIA, SE_ADIA,
     KC_B   , KC_LCTL, KC_Z   , KC_X   , KC_C   , KC_V   , KC_BSPC, KC_LSFT,   KC_RSFT, KC_NO  , KC_N   , KC_M   , KC_COMM, KC_DOT , SE_MINS, KC_DEL ,
                                ADJUST , KC_LALT, KC_ENT , KC_SPC , G_EXTRA,   KC_BSPC, KC_SPC , KC_ENT , KC_RALT, KC_RGUI,
     APP_KNB, KC_NO  , KC_NO  , KC_NO  , KC_NO  ,                                                    KC_NO  , KC_NO  , KC_NO  , KC_NO  , KC_NO
    ),

/*
 * Gaming Extra Layer: hold the innermost left thumb on the Gaming layer
 *
 * 6 to 0 replace 1 to 5. The letters are the right hand mirrored: each finger
 * types the key the same finger presses on the right half.
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |        |   6  |   7  |   8  |   9  |   0  |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |   P    |      |   O  |   I  |   U  |   Y  |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      |   L  |   K  |   J  |   H  |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * |        |      |   .  |   ,  |   M  |   N  |      |      |  |      |      |      |      |      |      |      |        |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |      |      |      | held |  |      |      |      |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_GAME_EXTRA] = LAYOUT_elora_hlc(
     _______, KC_6   , KC_7   , KC_8   , KC_9   , KC_0   ,                                       _______, _______, _______, _______, _______, _______,
     KC_P   , _______, KC_O   , KC_I   , KC_U   , KC_Y   ,                                       _______, _______, _______, _______, _______, _______,
     KC_NO  , _______, KC_L   , KC_K   , KC_J   , KC_H   ,                                       _______, _______, _______, _______, _______, _______,
     KC_NO  , _______, KC_DOT , KC_COMM, KC_M   , KC_N   , _______, _______,   _______, _______, _______, _______, _______, _______, _______, _______,
                                _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______,
     _______, _______, _______, _______, _______,                                                    _______, _______, _______, _______, _______
    ),

/*
 * Sym Layer: Symbols
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |  <   |  >   |  #   |  "   |  |   |                              |   ?  |  )   |  ]   |  }   |  !   |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      |  *   |  +   |  =   |  _   |                              |   $  |  (   |  [   |  {   |  ~   |  's␣   |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * | Shift/ |      |      |      |  &   |  @   |  $   |      |  |      |      |   '  |  %   |  ^   |  ;   |back  | Shift/ |
 * | lock   |      |      |      |      |      |      |      |  |      |      |      |      |      |      |tick  | lock   |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |      |      |      |      |  |      |      |      |      |      |
 *                        |      |      |      |      |      |  |      |      |      |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_SYM] = LAYOUT_elora_hlc(
      _______, _______, _______, _______, _______, _______,                                         _______, _______ ,_______, _______  , _______, _______,
      KC_NO  , KC_GRV ,S(KC_GRV),SE_HASH, SE_DQUO, A(KC_7),                                         SE_QUES, SE_RPRN ,SE_RBRC, LSA(KC_9), _______, KC_NO  ,
      KC_NO  , KC_NO , SE_ASTR ,SE_PLUS, SE_EQL , SE_UNDS,                                         SE_DLR , SE_LPRN ,SE_LBRC, LSA(KC_8), SE_TILD, POSS   ,
      SFTLLCK, KC_NO  , KC_NO   , KC_NO , SE_AMPR, SE_AT  , SE_DLR, _______,     _______, _______,  SE_QUOT, PERC    ,SE_CIRC, SE_SCLN  , SE_ACUT, SFTLLCK,
                                _______, _______, _______, _______, _______,     _______, _______,  _______, _______, _______,
     _______, _______,  _______, _______, _______,                                                               _______, _______, _______, _______, _______
    ),

    /*
 * Nav Layer: Navigation
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |   F1   |  F2  |  F3  |  F4  |  F5  |  F6  |                              |  F7  |  F8  |  F9  |  F10 |  F11 |   F12  |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      | PgUp |  ↑   | PgDn |      |                              |   +  |  7   |  8   |   9  |   *  |   :    |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      |  ←   |  ↓   | →    |      |                              |   =  |  4/  |  5/  |  6/  |   /  |        |
 * |        |      |      |      |      |      |                              |      | RGUI | RSFT | RALT | LCTL |        |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * | Shift/ |      | Home |      | End  |      |      |      |  |      |      |   -  |  1/  |  2/  |  3/  |  %/  | Shift/ |
 * | lock   |      |      |      |      |      |      |      |  |      |      |      |      |      |      |      | lock   |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |      |      |      |      |  |      |      |   0  |  <   |  >   |
 *                        |      |      |      |      |      |  |      |      |      |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_NAV] = LAYOUT_elora_hlc(
      KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5   , KC_F6  ,                                          KC_F7  , KC_F8  , KC_F9  , KC_F10 , KC_F11 , KC_F12 ,
      _______, KC_NO  , KC_PGUP, KC_UP  , KC_PGDN , KC_NO  ,                                          SE_PLUS, KC_7   , KC_8   , KC_9   , SE_ASTR, SE_COLN,
      HYPR_ESC,KC_NO  , KC_LEFT, KC_DOWN, KC_RIGHT, KC_NO  ,                                          SE_EQL , NV_RHM4, NV_RHM3, NV_RHM2, NV_RHM1, HYPR_ESC,
      SFTLLCK, KC_NO  , KC_HOME, KC_NO  , KC_END  , _______, _______,    _______, _______,  _______,  SE_MINS, KC_1   , KC_2   , KC_3   , PERC   , SFTLLCK,
                                 _______, _______ , _______, _______,    _______, _______,  _______,  KC_0, KC_GRV , S(KC_GRV),
      _______, _______,  _______, _______, _______ ,                                                            _______, _______, _______, _______, _______
    ),

 /*
 * Num Layer: Numbers on both hands
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |   F1   |  F2  |  F3  |  F4  |  F5  |  F6  |                              |  F7  |  F8  |  F9  |  F10 |  F11 |   F12  |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      |  7   |  8   |  9   |      |                              |      |  7   |  8   |   9  |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        | GUI  |  4/  |  5/  |  6/  |      |                              |      |  4/  |  5/  |  6/  | GUI  |        |
 * |        |      | LALT | LSFT | LCTL |      |                              |      | LCTL | LSFT | LALT |      |        |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * | Shift/ |      |  1   |  2   |  3   |  .   |      |      |  |      |      |   '  |  1   |  2   |  3   |      | Shift/ |
 * | lock   |      |      |      |      |      |      |      |  |      |      |      |      |      |      |      | lock   |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |  0   |      |      |      |  |      |      |   0  |      |      |
 *                        |      |      |      |      |      |  |      |      |      |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_NUM] = LAYOUT_elora_hlc(
      KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5  , KC_F6  ,                                          KC_F7  , KC_F8  , KC_F9  , KC_F10 , KC_F11 , KC_F12 ,
      KC_NO  , KC_NO  , KC_7   , KC_8   , KC_9   , KC_NO  ,                                          KC_NO  , KC_7   , KC_8   , KC_9   , KC_NO  , KC_NO  ,
      KC_NO  , KC_HM1 , NM_LHM2, NM_LHM3, NM_LHM4, KC_NO  ,                                          KC_NO  , NV_RHM4, NV_RHM3, NV_RHM2, KC_HM1 , KC_NO  ,
      SFTLLCK, KC_NO  , KC_1   , KC_2   , KC_3   , KC_DOT , _______,   _______,_______,  _______,    SE_QUOT, KC_1   , KC_2   , KC_3   , KC_NO  , SFTLLCK,
                                KC_NO  , KC_0    , KC_NO  , _______, _______,   _______, _______,    KC_0   , KC_NO  , KC_NO  ,
     _______, _______       ,  _______, _______, _______ ,                                                            _______, _______, _______, _______, _______
    ),

/*
 * Mouse Layer
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      | ↑Whl |  ↑   | ↓Whl |      |                              |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        | ←Whl |  ←   |  ↓   | →    | →Whl |                              |      | Acl0 | Acl1 | Acl2 |      |        |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * | Shift/ |      |      |      |      |      |      |      |  |      |      |      |      |      |      |      | Shift/ |
 * | lock   |      |      |      |      |      |      |      |  |      |      |      |      |      |      |      | lock   |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |Middle|Double|Left  |Right |  |      |      |      |      |      |
 *                        |      |click |click |click |click |  |      |      |      |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_MS] = LAYOUT_elora_hlc(
      KC_NO  , KC_NO  , KC_NO  , KC_NO  , KC_NO  , KC_NO   ,                                          _______, _______, _______, _______, _______, _______,
      KC_NO  , KC_NO  , MS_WHLU, MS_UP  , MS_WHLD, KC_NO   ,                                          _______, KC_NO  , KC_NO  , KC_NO  , _______, _______,
      _______, MS_WHLL, MS_LEFT, MS_DOWN, MS_RGHT, MS_WHLR ,                                          _______, MS_ACL0, MS_ACL1, MS_ACL2, _______, _______,
      SFTLLCK, KC_NO  , KC_NO  , KC_NO  , KC_NO  , KC_NO   , _______, _______,      _______, _______, _______, KC_NO  , KC_NO  , KC_NO  , _______, SFTLLCK,
                                 _______, MS_BTN3, MS_DBL  , MS_BTN1, MS_BTN2,      _______, _______, _______, _______, _______,
     _______, _______,  _______, _______, _______,                                                            _______, _______, _______, _______, _______
    ),
/*
 * Adjust Layer: Base layout, home row mods, lighting profile, backplate and RGB effect
 *
 * Left: the middle-finger column picks the profile (Flashy on/off, Gallium,
 * Gaming); the index-finger column steps the flashy backplate's mode, hue and
 * brightness. Right: lighting colour (hue, saturation) and brightness for
 * everything; next/previous effect only matters in the flashy profile. Space
 * turns the home row mods on and off, and glows green while they are on and red
 * while they are off.
 *
 * ,-------------------------------------------.                              ,-------------------------------------------.
 * |        |      |      |      |      |      |                              |      |      |      |      |      | PWR    |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |  BOOT  |      |      |Flashy|BPMode|      |                              |      |      |      |      |      |  BOOT  |
 * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
 * |        |      |      |Gallium|BPHue|      |                              | TOG  | SAI  | HUI  | VAI  | MOD  |        |
 * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
 * |        |      |      |Gaming|BPBri |      |      |      |  |      |      |      | SAD  | HUD  | VAD  | RMOD |        |
 * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
 *                        |      |      |      |      |      |  |      | Home |CG_   |      |      |
 *                        |      |      |      |      |      |  |      | mods |TOGG  |      |      |
 *                        `----------------------------------'  `----------------------------------'
 * ,-----------------------------------.                                              ,-----------------------------------.
 * |      |      |       |      |      |                                              |      |      |       |      |      |
 * `-----------------------------------'                                              `-----------------------------------'
 */
    [L_ADJUST] = LAYOUT_elora_hlc(
      _______, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, KC_PWR ,
      QK_BOOT, _______, _______, FLASHY , BP_MODE, _______,                                       _______, _______, _______, _______, _______, QK_BOOT,
      _______, _______, _______, GALLIUM, BP_HUE , _______,                                       RM_TOGG, RM_SATU, RM_HUEU, RM_VALU, RM_NEXT, _______,
      _______, _______, _______, GAMING , BP_BRI , _______,_______, _______, _______, _______, _______, RM_SATD, RM_HUED, RM_VALD, RM_PREV, _______,
                                _______, _______, _______, _______,_______, _______, HM_TOGG, CG_TOGG, _______, _______,
     _______, _______,  _______, _______, _______,                                                      _______, _______, _______, _______, _______
    ),

// /*
//  * Layer template
//  *
//  * ,-------------------------------------------.                              ,-------------------------------------------.
//  * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
//  * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
//  * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
//  * |--------+------+------+------+------+------|                              |------+------+------+------+------+--------|
//  * |        |      |      |      |      |      |                              |      |      |      |      |      |        |
//  * |--------+------+------+------+------+------+-------------.  ,-------------+------+------+------+------+------+--------|
//  * |        |      |      |      |      |      |      |      |  |      |      |      |      |      |      |      |        |
//  * `----------------------+------+------+------+------+------|  |------+------+------+------+------+----------------------'
//  *                        |      |      |      |      |      |  |      |      |      |      |      |
//  *                        |      |      |      |      |      |  |      |      |      |      |      |
//  *                        `----------------------------------'  `----------------------------------'
//  * ,-----------------------------------.                                              ,-----------------------------------.
//  * |      |      |       |      |      |                                              |      |      |       |      |      |
//  * `-----------------------------------'                                              `-----------------------------------'
//  */
//     [_LAYERINDEX] = LAYOUT_elora_hlc(
//       _______, _______, _______, _______, _______, _______,                                     _______, _______, _______, _______, _______, _______,
//       _______, _______, _______, _______, _______, _______,                                     _______, _______, _______, _______, _______, _______,
//       _______, _______, _______, _______, _______, _______,                                     _______, _______, _______, _______, _______, _______,
//       _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
//                                  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
//      _______, _______,  _______, _______, _______,                                                       _______, _______, _______, _______, _______
//     ),
//
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [L_GALLIUM] =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(APP_CW , APP_CCW), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_PLAIN]   =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_GAME]    =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_GAME_EXTRA] = {   ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_SYM]     =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(CW_WIN , CCW_WIN), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_NAV]     =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_NUM]     =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(CW_WIN , CCW_WIN), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_MS]      =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(CW_WIN , CCW_WIN), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  },
    [L_ADJUST]  =  {     ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)  }
};
#endif


bool remember_last_key_user(uint16_t keycode, keyrecord_t* record,
                            uint8_t* remembered_mods) {
    switch (keycode) {
        case CW_TOGG:
        case KC_ESC:
        case LARCANE:
        case RARCANE:
        case SENTENCE_CASE_TOGGLE:
        case APP_CW:
        case APP_CCW:
        case APP_KNB:
        case GALLIUM:
        case GAMING:
        case HM_TOGG:
        case FLASHY:
        case BP_MODE:
        case BP_HUE:
        case BP_BRI:
            return false;  // Magic keys will ignore the above keycodes.
    }
    return true;  // Other keys can be repeated.
}


void double_tap(uint16_t keycode) {
    tap_code16(keycode);
    wait_ms(50);
    tap_code16(keycode);
}

static bool process_leader_layer_passthrough(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case QK_MOMENTARY ... QK_MOMENTARY_MAX: {
            const uint8_t layer = QK_MOMENTARY_GET_LAYER(keycode);

            if (record->event.pressed) {
                layer_on(layer);
            } else {
                layer_off(layer);
            }

            return false;  // Hide this layer key from Leader.
        }

        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX: {
            // Only intercept a held LT(...). Tapped LT keys should continue to
            // behave as their tap key in Leader sequences.
            if (record->tap.count == 0) {
                const uint8_t layer = QK_LAYER_TAP_GET_LAYER(keycode);

                if (record->event.pressed) {
                    layer_on(layer);
                } else {
                    layer_off(layer);
                }

                return false;  // Hide this layer key from Leader.
            }
            break;
        }
    }

    return true;
}

// While the app switcher is active, tapping H, A or E controls it instead of
// typing. Returns true if it used the key.
static bool process_app_switcher_letter(uint16_t keycode, keyrecord_t *record) {
    const bool held_mod = IS_QK_MOD_TAP(keycode) && record->tap.count == 0;

    if (!app_switcher_active || held_mod) {
        return false;
    }

    switch (get_tap_keycode(keycode)) {
        // Selects the current app.
        case SE_H:
            end_app_switcher_with_selection();
            return true;

        // Quits the highlighted app (Cmd+Q on macOS) or closes the highlighted
        // window (Delete on Windows). Q shares the encoder hand and is awkward
        // to reach.
        case SE_A:
            app_switcher_quit_selected();
            return true;

        // Stops or restarts the timeout.
        case SE_E:
            toggle_app_switcher_pause();
            return true;
    }
    return false;
}

// Combo key handling
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode != LARCANE && keycode != RARCANE) {
        arcane_other_key(record);
    }

    // Held mouse layer keys go through ploopy.c so the automatic mouse layer
    // timeout cannot switch the layer off while one of them is held.
    switch (keycode) {
        case SPC_MS:
        case MSE_DOT:
            if (record->tap.count == 0) {
                ploopy_mouse_hold(record->event.pressed);
                return false;
            }
            break;
    }

    if (leader_sequence_active()) {
        if (!process_leader_layer_passthrough(keycode, record)) {
            return false;
        }
    }

    // Handle key press events
    if (record->event.pressed) {
        if (process_app_switcher_letter(keycode, record)) {
            return false;
        }

        switch (keycode) {
            // App switcher controls
            case APP_CW:
                app_switch(KC_LEFT);
                return false;
            case APP_CCW:
                app_switch(KC_RIGHT);
                return false;
            case APP_KNB:
                // Selects in the app switcher, otherwise mutes.
                if (app_switcher_active) {
                    end_app_switcher_with_selection();
                } else {
                    tap_code(KC_MUTE);
                }
                return false;

            // Mouse double click
            case MS_DBL:
                double_tap(MS_BTN1);
                return false;

            // Base layer keys on Adjust. Gaming leaves the home row mods
            // setting alone, so it is unchanged on the way back to Gallium.
            case GALLIUM:
                default_layer_and(~GAME_BIT);
                return false;
            case GAMING:
                default_layer_or(GAME_BIT);
                return false;
            case HM_TOGG:
                default_layer_xor(PLAIN_BIT);
                return false;

            // Lighting profile and backplate keys on Adjust.
            case FLASHY:
                lighting_toggle_flashy();
                return false;
            case BP_MODE:
                lighting_next_backplate_mode();
                return false;
            case BP_HUE:
                lighting_next_backplate_hue();
                return false;
            case BP_BRI:
                lighting_next_backplate_brightness();
                return false;

            // Possessive 's followed by a space. A following Arcane key acts
            // on the space.
            case POSS:
                tap_code16(SE_QUOT);
                tap_code(KC_S);
                tap_code(KC_SPC);
                set_last_keycode(KC_SPC);
                set_last_mods(0);
                return false;
        }
    }

    switch (keycode) {
        // Arcane keys need both press and release events for held repeats.
        case LARCANE:
            process_left_arcane(record);
            return false;
        case RARCANE:
            process_right_arcane(record);
            return false;
        case MEH_LD:
        case KC_SCROLL_LOCK:
            if (record->tap.count && record->event.pressed) {
                leader_start();
                return false;
            }
            break;
        case SFTLLCK:
            if (record->tap.count && record->event.pressed) {
                // Toggle the lock on the highest layer.
                layer_lock_invert(get_highest_layer(layer_state));
                return false;
            }
            break;
    }

    return true;
}

void sentence_case_sync_handler(uint8_t in_size, const void* in_data,
                                uint8_t out_size, void* out_data) {
    if (in_size == sizeof(sentence_case_on_synced)) {
        memcpy(&sentence_case_on_synced, in_data, sizeof(sentence_case_on_synced));
    }
}

void sentence_case_primed_sync_handler(uint8_t in_size, const void* in_data,
                                       uint8_t out_size, void* out_data) {
    if (in_size == sizeof(sentence_case_primed_synced)) {
        memcpy(&sentence_case_primed_synced, in_data, sizeof(sentence_case_primed_synced));
    }
}

static bool lighting_save_pending = false;

void lighting_sync_handler(uint8_t in_size, const void* in_data,
                           uint8_t out_size, void* out_data) {
    uint16_t packed;
    if (in_size == sizeof(packed)) {
        memcpy(&packed, in_data, sizeof(packed));
        lighting_set_packed(packed);
        lighting_save_pending = true; // Saved from the main loop, not here.
    }
}

// Called when Adjust changes the base layers. Typing helpers that
// would change game keys are turned off while gaming, and the automatic mouse
// layer is too, since it would turn the WASD keys into mouse keys.
layer_state_t default_layer_state_set_user(layer_state_t state) {
    const bool gaming = state & GAME_BIT;

    ploopy_set_auto_layer(!gaming);
    if (gaming) {
        caps_word_off();
        sentence_case_clear();
    }
    return state;
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(SENTENCE_CASE_SYNC, sentence_case_sync_handler);
    transaction_register_rpc(SENTENCE_CASE_PRIMED_SYNC, sentence_case_primed_sync_handler);
    transaction_register_rpc(LEADER_SYNC, keymap_leader_sync_handler);
    transaction_register_rpc(LIGHTING_SYNC, lighting_sync_handler);
    lighting_init();
    ploopy_init(L_MS);

    // Always start in Gallium with home row mods on, whatever was saved before.
    default_layer_set((layer_state_t)1 << L_GALLIUM);
}

void housekeeping_task_user(void) {
    ploopy_task();

    if (is_keyboard_master()) {
        static uint8_t last_sentence        = 0xFF;
        static uint8_t last_sentence_primed = 0xFF;
        static uint8_t last_leader          = 0xFF;
        uint8_t now_sentence                = is_sentence_case_on() ? 1 : 0;
        uint8_t now_sentence_primed         = is_sentence_case_primed() ? 1 : 0;
        uint8_t now_leader                  = keymap_leader_is_active() ? 1 : 0;

        sentence_case_on_synced     = now_sentence;
        sentence_case_primed_synced = now_sentence_primed;

        if (now_sentence != last_sentence && is_transport_connected()) {
            transaction_rpc_send(SENTENCE_CASE_SYNC, sizeof(now_sentence), &now_sentence);
            last_sentence = now_sentence;
        }

        if (now_sentence_primed != last_sentence_primed && is_transport_connected()) {
            transaction_rpc_send(SENTENCE_CASE_PRIMED_SYNC, sizeof(now_sentence_primed), &now_sentence_primed);
            last_sentence_primed = now_sentence_primed;
        }

        if (now_leader != last_leader && is_transport_connected()) {
            transaction_rpc_send(LEADER_SYNC, sizeof(now_leader), &now_leader);
            last_leader = now_leader;
        }

        // Lighting settings: resend until the other half has them.
        static uint16_t last_lighting = 0;
        uint16_t        now_lighting  = lighting_packed();
        if (now_lighting != last_lighting && is_transport_connected() &&
            transaction_rpc_send(LIGHTING_SYNC, sizeof(now_lighting), &now_lighting)) {
            last_lighting = now_lighting;
        }
    } else if (lighting_save_pending) {
        // Keep the same lighting settings on both halves, whichever has the cable.
        lighting_save_pending = false;
        eeconfig_update_user(lighting_packed());
    }
}

bool led_update_user(led_t led_state) {
    return ploopy_led_update(led_state);
}

#if defined(RAW_ENABLE)
void raw_hid_receive(uint8_t *data, uint8_t length) {
    ploopy_raw_hid_receive(data, length);
}
#endif


// Timeout handling
void matrix_scan_user(void) {
    app_switcher_task();

    if (app_switcher_timed_out()) {
        end_app_switcher_with_selection();
    }
}

// RGB Profiles - Functions moved to rgb_config.c
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    static const layer_rgb_config_t *const active_layer_rgb_configs[] = {
        [L_SYM]    = &symbol_layer_config,
        [L_NUM]    = &num_layer_config,
        [L_MS]     = &mouse_layer_config,
        [L_NAV]    = &nav_layer_config,
    };

    const uint8_t layer = get_highest_layer(layer_state);

    // Gaming has its own lighting; only Adjust is drawn on top of it.
    if (is_gaming()) {
        set_game_rgb(layer == L_GAME_EXTRA);
        if (layer == L_ADJUST) {
            set_adjust_rgb(true, home_row_mods_on());
        }
        return false;
    }

    if (lighting_is_flashy()) {
        // Flashy profile: QMK's RGB effect shows on the keys.
        set_flashy_backplate();
    } else {
        // Base colour on all keys, from the RGB colour settings
        set_base_rgb();
    }

    if (is_caps_word_on()) {
        set_layer_rgb_by_configs(&caps_word_layer_config);
    }

    if (keymap_leader_is_active_synced()) {
        set_layer_rgb_by_configs(&leader_layer_config);
    }

    // Apply RGB for the highest active layer
    if (layer < ARRAY_SIZE(active_layer_rgb_configs) && active_layer_rgb_configs[layer] != NULL) {
        set_layer_rgb_by_configs(active_layer_rgb_configs[layer]);
    }

    if ((get_oneshot_mods() | get_oneshot_locked_mods()) & MOD_MASK_SHIFT) {
        set_layer_rgb_by_configs(&oneshot_shift_layer_config);
    }

    if (sentence_case_primed_synced) {
        set_layer_rgb_by_configs(&sentence_case_primed_layer_config);
    } else if (sentence_case_on_synced) {
        set_layer_rgb_by_configs(&sentence_case_layer_config);
    }

    // Adjust last, so its key colours are never covered.
    if (layer == L_ADJUST) {
        set_adjust_rgb(false, home_row_mods_on());
    }

    return false;
}

// rgb matrix shutdown user function
bool shutdown_user(bool jump_to_bootloader) {

    if (jump_to_bootloader) {
        // red for bootloader
        set_bootloader_rgb();
    } else {
        // off for soft reset
        rgb_matrix_set_color_all(RGB_OFF);
    }
    // force flushing -- otherwise will never happen
    rgb_matrix_update_pwm_buffers();
    // false to not process kb level
    return false;
}

bool get_speculative_hold(uint16_t keycode, keyrecord_t* record) {
  return (QK_MOD_TAP_GET_MODS(keycode) & (MOD_LALT | MOD_LGUI)) == 0;
}


// Sentence Case behavior for Swedish layout
// Adds support for äåö as letters and ?! as sentence-ending punctuation
char sentence_case_press_user(uint16_t keycode, keyrecord_t* record, uint8_t mods) {
    // Never capitalize game keys.
    if (is_gaming()) {
        sentence_case_clear();
        return '\0';
    }

    const uint16_t original_keycode = keycode;
    // Unwrap "modded keycodes" like S(KC_MINS) used by SE_QUES.
    if (IS_QK_MODS(keycode)) {
        mods |= QK_MODS_GET_MODS(keycode);
        keycode = QK_MODS_GET_BASIC_KEYCODE(keycode);
    }

    // Only allow Shift and RAlt (AltGr) as active modifiers.
    if ((mods & ~(MOD_MASK_SHIFT | MOD_BIT(KC_RALT))) == 0) {
        const bool shifted = (mods & MOD_MASK_SHIFT) != 0;
        const bool is_closing_paren_key = (original_keycode == SE_RPRN) ||
                                          (keycode == KC_9 && shifted);
        const bool is_double_quote_key = (original_keycode == SE_DQUO) ||
                                         (keycode == KC_2 && shifted);

        if (is_closing_paren_key || is_double_quote_key) {
            return '\'';
        }

        // Hack: clear the primed state before classifying an unshifted digit as
        // a word character. This keeps numbered lists working without letting
        // Sentence Case turn a leading 1 or 2 into ! or ".
        if (!shifted && keycode >= KC_1 && keycode <= KC_0 && is_sentence_case_primed()) {
            sentence_case_clear();
        }

        switch (keycode) {
            case LARCANE:
            case RARCANE:
                return '\'';

            // Letters: A-Z plus Swedish ÅÄÖ
            case KC_A ... KC_Z:
            case KC_LBRC:  // SE_ARNG (Å)
            case KC_QUOT:  // SE_ADIA (Ä)
            case KC_SCLN:  // SE_ODIA (Ö)
                return 'a';

            // Digits count as word characters, so numbered bullets like
            // "1. item" prime Sentence Case after the following space/enter.
            // Shift+1 is still sentence-ending punctuation (!).
            case KC_1:
                return shifted ? '.' : 'a';
            case KC_2 ... KC_0:
                return shifted ? '#' : 'a';

            // Sentence-ending punctuation: . : ? !
            case KC_DOT:   // Swedish: . unshifted, : shifted (SE_COLN)
                return '.';
            case KC_MINS:  // Shift+- = ? (SE_QUES) on Swedish layout
                return shifted ? '.' : '#';

            // Space
            case KC_SPC:
                return ' ';

            // Enter should behave like space for sentence case.
            case KC_ENT:
            case KC_KP_ENTER:
                return ' ';

            case KC_NUHS:  // SE_QUOT (')
                return '\'';

            // Symbol keys (backspaceable but not part of a word)
            case KC_AT ... KC_RPRN:
            case KC_UNDS ... KC_COLN:
            case KC_GRV:
            case KC_COMM:
            case KC_SLSH:
                return '#';
        }
    }

    // For any other key, clear state and ignore.
    sentence_case_clear();
    return '\0';
}


// Caps Word behavior
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        case SE_ADIA:
        case SE_ODIA:
        case SE_ARNG:
        case KC_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to next key.
            return true;

        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
        case SE_UNDS:
        case KC_UP:
        case KC_DOWN:
        case KC_LEFT:
        case KC_RIGHT:
            return true;

        default:
            return false;  // Deactivate Caps Word.
    }
}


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
