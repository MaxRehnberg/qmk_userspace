#ifndef GALLIUM_DEFS_H
#define GALLIUM_DEFS_H

// Layers and key names, shared by all files of this keymap.

#include QMK_KEYBOARD_H
#include "keymap_swedish.h"

// L_GALLIUM, L_PLAIN and L_GAME are the base layers, and they come first: QMK
// uses the highest active layer, so Adjust and the other momentary layers must
// stay above them. L_PLAIN is on while the home row mods are off.
enum layers {
    L_GALLIUM = 0,
    L_PLAIN,
    L_GAME,
    L_GAME_EXTRA,
    L_SYM,
    L_NUM,
    L_MS,
    L_NAV,
    L_ADJUST,
};

// The base layers are kept in QMK's default layer state, which it also sends to
// the other half. Gallium is always there; these two go on top of it.
#define PLAIN_BIT ((layer_state_t)1 << L_PLAIN)
#define GAME_BIT ((layer_state_t)1 << L_GAME)

static inline bool is_gaming(void) {
    return default_layer_state & GAME_BIT;
}

static inline bool home_row_mods_on(void) {
    return !(default_layer_state & PLAIN_BIT);
}

// Keys
#define PREFIX LCMD(KC_SPC)
#define BKSLSH LSA(KC_7)
#define PERC LSFT(KC_5)
#define G_EXTRA MO(L_GAME_EXTRA)

#define ADJUST MO(L_ADJUST)
#define OSFT OSM(MOD_LSFT) // One-shot Shift

#define HYPR_ESC MT(MOD_LCTL | MOD_LALT | MOD_LSFT | MOD_LGUI, KC_ESC)

#define CW_WIN SGUI(KC_GRV)
#define CCW_WIN LGUI(KC_GRV)

enum custom_keycodes { MS_DBL = SAFE_RANGE, APP_KNB, APP_CW, APP_CCW, LEAD, LARCANE, RARCANE, POSS, GALLIUM, GAMING, HM_TOGG, FLASHY, BP_MODE, BP_HUE, BP_BRI };
#define SCASE SENTENCE_CASE_TOGGLE                      // Alias for built-in Sentence Case toggle
#define SFTLLCK LSFT_T(KC_0)                            // Locks layer on tap, shift on hold. KC_0 is arbitrary placeholder
#define MEH_LD MT(MOD_LCTL | MOD_LALT | MOD_LSFT, LEAD) // Meh or Leader

// Home row positions
#define HM1 MOD_LGUI
#define HM2 MOD_LALT
#define HM3 MOD_LSFT
#define HM4 MOD_LCTL
// Each hand has its own Shift, so letting go of one keeps the other. The other
// mods are left ones on both hands, because right Alt is AltGr on Windows.
#define HM3_RIGHT MOD_RSFT

// The pinky's home row mod as a key of its own, without a letter
#define KC_HM1 KC_LGUI

// Gallium
// Left side
#define GH_LHM4 MT(HM4, SE_C)
#define GH_LHM3 MT(HM3, SE_T)
#define GH_LHM2 MT(HM2, SE_R)
#define GH_LHM1 MT(HM1, SE_N)
// Right side
#define GH_RHM4 MT(HM4, SE_H)
#define GH_RHM3 MT(HM3_RIGHT, SE_A)
#define GH_RHM2 MT(HM2, SE_E)
#define GH_RHM1 MT(HM1, SE_I)

// Layer-tap keys
#define ENT_SYM LT(L_SYM, KC_ENT)
#define S_NUM LT(L_NUM, SE_S)
#define SPC_MS LT(L_MS, KC_SPC)
#define TAB_NAV LT(L_NAV, KC_TAB)
#define SYM_P LT(L_SYM, SE_P)
#define NAV_F LT(L_NAV, SE_F)
#define MSE_DOT LT(L_MS, KC_DOT)

// Nav
// Right side
#define NV_RHM4 MT(HM4, KC_4)
#define NV_RHM3 MT(HM3_RIGHT, KC_5)
#define NV_RHM2 MT(HM2, KC_6)
#define NV_RHM1 MT(HM1, BKSLSH) // process_record_user types the backslash

// Numbers
// Left side
#define NM_LHM2 MT(HM2, KC_4)
#define NM_LHM3 MT(HM3, KC_5)
#define NM_LHM4 MT(HM4, KC_6)

#endif // GALLIUM_DEFS_H
