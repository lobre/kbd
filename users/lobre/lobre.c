// What native QMK lacks to behave like keyd.conf.
#include "lobre.h"

#define OVERLOAD_TAP_TIMEOUT 1000 // keyd overload_tap_timeout
#define TIMEOUT_MS 250            // keyd timeout()

static bool ctrl_held(void) {
    return get_mods() & MOD_MASK_CTRL;
}

// Delays from keyd.conf. With ctrl, space waits longer so a slow C-space
// still reaches tmux. Without ctrl, arrowing h/l are plain arrows.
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

// Tap then hold repeats the tap, like the qt_* layers in keyd.conf.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SPC_UP:
            if (ctrl_held()) return 0; // none on C-space in keyd
            // fall through
        case TAB_NUMPAD:
        case BSPC_T:
        case AR_PGDN:
        case AR_PGUP:
            return get_tapping_term(keycode, record);
    }
    return 0;
}

// Hold as soon as another key goes down, like keyd's overload().
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CTL_ESC:
        case CTL_ENT:
        case TAB_NUMPAD:
        case QK_ONE_SHOT_MOD ... QK_ONE_SHOT_MOD_MAX:
            return true;
        case SPC_UP:
            return ctrl_held();
    }
    return false;
}

// Send capslock alone: without shift or pending one-shots.
static void togglem_caps(void) {
    uint8_t shift = get_mods() & MOD_MASK_SHIFT;
    clear_oneshot_mods();
    del_mods(shift);
    tap_code(KC_CAPS);
    add_mods(shift);
    send_keyboard_report();
}

// Replace _UPPER with layer until space goes up, and hold key.
static void swapm(uint8_t layer, uint16_t key) {
    layer_off(_UPPER);
    layer_on(layer);
    register_code16(key);
}

// Hold for C-backspace. With left shift, send delete without the shift,
// as shift+delete cuts.
static void backspace(bool pressed, bool tap) {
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
}

// QMK sends a tap-hold key once decided, but releases an earlier modifier
// at once: shift+enter can come out as enter. keyd keeps the order, so send
// the tap before the modifier goes up and drop the late one.
static uint16_t pending_overload, sent_early;

// The modifier of a one-shot or mod-tap key as in get_mods(), else 0.
static uint8_t mod_of(uint16_t keycode) {
    uint8_t mods = IS_QK_ONE_SHOT_MOD(keycode) ? QK_ONE_SHOT_MOD_GET_MODS(keycode) : IS_QK_MOD_TAP(keycode) ? QK_MOD_TAP_GET_MODS(keycode) : 0;
    return mods & 0x10 ? (mods & 0xF) << 4 : mods;
}

// One-shot keys down, active or not yet, and the ones alt_layer forced.
static uint8_t oneshot_held, forced;

// With alt, send tab on press and never the numpad, like keyd's [alt]
// layer. A one-shot down for less than the tapping term is not active yet:
// register it here.

static bool alt_layer(uint16_t keycode, bool pressed) {
    static bool sent;
    if (keycode == TAB_NUMPAD && pressed && (get_mods() | oneshot_held) & MOD_BIT(KC_LALT)) {
        uint8_t mods = oneshot_held & ~get_mods();
        forced |= mods;
        register_mods(mods);
        register_code(KC_TAB);
        return sent = true;
    } else if (keycode == TAB_NUMPAD && !pressed && sent) {
        unregister_code(KC_TAB);
        sent = false;
        return true;
    }
    return false;
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;
    if (IS_QK_ONE_SHOT_MOD(keycode)) {
        oneshot_held = pressed ? oneshot_held | mod_of(keycode) : oneshot_held & ~mod_of(keycode);
    }
    if (alt_layer(keycode, pressed)) return false;

    switch (keycode) {
        case TAB_NUMPAD:
        case CTL_ESC:
        case CTL_ENT:
        case BSPC_T:
        case SPC_UP:
            if (pressed) pending_overload = keycode;
    }
    if (!pressed && pending_overload && keycode != pending_overload && get_mods() & mod_of(keycode)) {
        if (pending_overload == BSPC_T) {
            backspace(true, true);
            backspace(false, true);
        } else {
            tap_code(pending_overload & 0xFF);
        }
        sent_early       = pending_overload;
        pending_overload = 0;
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;
    bool tap     = record->tap.count;

    // A one-shot forced by alt_layer: drop its events, release it on key up.
    if (IS_QK_ONE_SHOT_MOD(keycode) && forced & mod_of(keycode)) {
        if (!pressed) {
            unregister_mods(mod_of(keycode));
            forced &= ~mod_of(keycode);
        }
        return false;
    }

    // Decided. If its tap went out early, drop it. A hold goes through.
    if (pressed && keycode == pending_overload) pending_overload = 0;
    if (keycode == sent_early) {
        if (!tap || !pressed) sent_early = 0;
        if (tap) return false;
    }

    switch (keycode) {
        // Both shifts toggle capslock, one shift turns it off. QMK only has
        // Caps Word.
        case ONE_LSFT:
        case ONE_RSFT: {
            uint8_t other = keycode == ONE_LSFT ? MOD_BIT(KC_RSFT) : MOD_BIT(KC_LSFT);
            if (pressed && (host_keyboard_led_state().caps_lock || (get_mods() | get_oneshot_mods()) & other)) {
                togglem_caps();
                return false;
            }
            return true;
        }

        case BSPC_T:
            backspace(pressed, tap);
            return false;

        // With ctrl, hold for home/end. In _UPPER without ctrl, swap to
        // _ARROWING like j/k.
        case AR_LEFT:
        case AR_RGHT:
            if (tap) return true;
            if (pressed && !ctrl_held() && IS_LAYER_ON(_UPPER)) {
                swapm(_ARROWING, keycode == AR_LEFT ? KC_LEFT : KC_RGHT);
            } else if (!pressed) {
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

        // Hold for end/home.
        case AR_PGDN:
        case AR_PGUP:
            if (tap) return true;
            if (pressed) tap_code(keycode == AR_PGDN ? KC_END : KC_HOME);
            return false;

        case SW_DOWN ... SW_STAB: {
            static const uint16_t keys[] = {KC_DOWN, KC_UP, KC_TAB, S(KC_TAB)};
            uint16_t              key    = keys[keycode - SW_DOWN];
            if (pressed) {
                swapm(keycode >= SW_TAB ? _TABBING : _ARROWING, key);
            } else {
                unregister_code16(key);
            }
            return false;
        }

        case SPC_UP:
            // Swapped layers end with space.
            if (!pressed) {
                layer_off(_ARROWING);
                layer_off(_TABBING);
            }
            return true;

        case NUM_0:
            // Hold for altgr, with the letters back.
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
