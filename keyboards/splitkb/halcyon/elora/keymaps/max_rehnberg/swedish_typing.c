// Swedish letters and symbols for Sentence Case and Caps Word
#include "gallium_defs.h"
#include "sentence_case.h"

// Sentence Case: adds support for äåö as letters and ?! as sentence-ending punctuation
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

// Caps Word: the keys that keep it going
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
