// What native QMK keycodes don't do on their own, to behave like keyd.conf.
#include "lobre.h"

#define OVERLOAD_TAP_TIMEOUT 1000 // keyd overload_tap_timeout
#define TIMEOUT_MS 250            // keyd timeout()

static bool ctrl_held(void) {
    return get_mods() & MOD_MASK_CTRL;
}

// Keys with a hold action below wait longer. Without ctrl, arrowing h/l
// are plain arrows: no delay. With ctrl, a slow space tap still sends
// C-space (tmux prefix).

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SPC_UP:
            return ctrl_held() ? OVERLOAD_TAP_TIMEOUT : TAPPING_TERM;
        case AR_LEFT:
        case AR_RGHT:
            if (!ctrl_held()) return 0;
            // fall through
        case BSPC_T:
        case AR_PGDN:
        case AR_PGUP:
            return TIMEOUT_MS;
    }
    return TAPPING_TERM;
}

// Held as soon as another key is pressed, without waiting for the delay.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CTL_ESC:
        case CTL_ENT:
        case TAB_NUM:
        case QK_ONE_SHOT_MOD ... QK_ONE_SHOT_MOD_MAX:
            return true;
        case SPC_UP:
            return ctrl_held();
    }
    return false;
}

// Capslock alone: without shift, and dropping pending one-shots.
static void toggle_caps(void) {
    uint8_t shift = get_mods() & MOD_MASK_SHIFT;
    clear_oneshot_mods();
    del_mods(shift);
    tap_code(KC_CAPS);
    add_mods(shift);
    send_keyboard_report();
}

// Space + key: swap _UPPER for _ARROW or _TABBING until space is
// released, and hold the key.

static void swap_layer(uint16_t keycode, bool pressed) {
    static const uint16_t keys[] = {KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_TAB, S(KC_TAB)};
    uint16_t              key    = keys[keycode - SW_LEFT];

    if (pressed) {
        layer_off(_UPPER);
        layer_on(keycode == SW_TAB || keycode == SW_STAB ? _TABBING : _ARROW);
        register_code16(key);
    } else {
        unregister_code16(key);
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;
    bool tap     = record->tap.count;

    switch (keycode) {
        // Both shifts (held or one-shot) toggle capslock, a shift turns it
        // off. QMK only has Caps Word.
        case ONE_LSFT:
        case ONE_RSFT: {
            uint8_t other = keycode == ONE_LSFT ? MOD_BIT(KC_RSFT) : MOD_BIT(KC_LSFT);
            if (pressed && (host_keyboard_led_state().caps_lock || (get_mods() | get_oneshot_mods()) & other)) {
                toggle_caps();
                return false;
            }
            return true;
        }

        // Hold: C-backspace. With left shift: delete, without the shift
        // (shift+delete is cut).
        case BSPC_T: {
            static uint16_t sent;
            if (pressed) {
                uint8_t lshift = get_mods() & MOD_BIT(KC_LSFT);
                sent           = (lshift || get_oneshot_mods() & MOD_BIT(KC_LSFT)) ? KC_DEL : tap ? KC_BSPC : C(KC_BSPC);
                del_oneshot_mods(MOD_BIT(KC_LSFT));
                del_mods(lshift);
                register_code16(sent);
                add_mods(lshift); // still held: back from the next report
            } else {
                unregister_code16(sent);
            }
            return false;
        }

        // Plain arrows, but with ctrl a hold jumps to home/end.
        case AR_LEFT:
        case AR_RGHT:
            if (tap) return true;
            if (!pressed) {
                unregister_code(keycode == AR_LEFT ? KC_LEFT : KC_RGHT);
            } else if (ctrl_held()) {
                uint8_t ctrl = get_mods() & MOD_MASK_CTRL;
                del_mods(ctrl);
                tap_code(keycode == AR_LEFT ? KC_HOME : KC_END);
                add_mods(ctrl);
                send_keyboard_report();
            } else {
                register_code(keycode == AR_LEFT ? KC_LEFT : KC_RGHT);
            }
            return false;

        // Hold: end/home.
        case AR_PGDN:
        case AR_PGUP:
            if (tap) return true;
            if (pressed) tap_code(keycode == AR_PGDN ? KC_END : KC_HOME);
            return false;

        case SW_LEFT ... SW_STAB:
            swap_layer(keycode, pressed);
            return false;

        case SPC_UP:
            // The swapped layers belong to the space key.
            if (!pressed) {
                layer_off(_ARROW);
                layer_off(_TABBING);
            }
            return true;

        case NUM_0:
            // Hold: altgr, with the letters back (_NUM_AG).
            if (!tap) {
                if (pressed) {
                    register_mods(MOD_BIT(KC_RALT));
                } else {
                    unregister_mods(MOD_BIT(KC_RALT));
                }
            }
            return true;
    }
    return true;
}
