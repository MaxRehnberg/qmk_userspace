#ifndef GALLIUM_DEFS_H
#define GALLIUM_DEFS_H

// The gaming layers come right after Gallium: QMK uses the highest active
// layer, so Adjust and the other momentary layers must stay above them.
enum layers {
    L_GALLIUM = 0,
    L_GAME,
    L_GAME_EXTRA,
    L_SYM,
    L_NUM,
    L_MS,
    L_NAV,
    L_ADJUST,
};

// Home row positions
#define HM1 MOD_LGUI
#define HM2 MOD_LALT
#define HM3 MOD_LSFT
#define HM4 MOD_LCTL

// Home row modifier keycodes (for non-modtap usage)
#define KC_HM1 KC_LGUI
#define KC_HM2 KC_LALT
#define KC_HM3 KC_LSFT
#define KC_HM4 KC_LCTL

// Gallium
// Left side
#define GH_LHM4 MT(HM4, SE_C)
#define GH_LHM3 MT(HM3, SE_T)
#define GH_LHM2 MT(HM2, SE_R)
#define GH_LHM1 MT(HM1, SE_N)
// Right side
#define GH_RHM4 MT(HM4, SE_H)
#define GH_RHM3 MT(HM3, SE_A)
#define GH_RHM2 MT(HM2, SE_E)
#define GH_RHM1 MT(HM1, SE_I)

// Layer-tap keys. Repeat and the Arcane keys see these keycodes, not the
// plain letters, so arcane.c matches on them too.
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
#define NV_RHM3 MT(HM3, KC_5)
#define NV_RHM2 MT(HM2, KC_6)
#define NV_RHM1 MT(HM1, BKSLSH)

// Numbers
// Left side
#define NM_LHM2 MT(HM2, KC_4)
#define NM_LHM3 MT(HM3, KC_5)
#define NM_LHM4 MT(HM4, KC_6)

#endif // GALLIUM_DEFS_H
