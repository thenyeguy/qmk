#include QMK_KEYBOARD_H

// Define a weak per-keymap handler to allow keymap files to add more custom keycodes.
__attribute__ ((weak))
bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    return process_record_keymap(keycode, record);
}

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t* tap_hold_record,
                      uint16_t other_keycode, keyrecord_t* other_record) {
    // Always allow chording with space:
    if (other_keycode == KC_SPC) {
        return true;
    }

    // Allow specific shortcuts with left hand.
    switch (tap_hold_keycode) {
        case LGUI_T(KC_A): {
            switch (other_keycode) {
                case KC_X:
                case KC_C:
                case KC_V:
                case KC_W: return true;
                default: break;
            }
            break;
        }
        case LCTL_T(KC_R): {
            switch (other_keycode) {
                case KC_C: return true;
                case KC_D: return true;
                default: break;
            }
            break;
        }
        default: break;
    }

    return get_chordal_hold_default(tap_hold_record, other_record);
}

bool get_speculative_hold(uint16_t keycode, keyrecord_t* record) {
    switch (keycode) {
        // Apply to left hand mods:
        case LGUI_T(KC_A):
        case LCTL_T(KC_R):
        case LALT_T(KC_S):
        case LSFT_T(KC_T):
            return true;
    }
    return false;
}
