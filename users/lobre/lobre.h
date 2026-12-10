// Shared keymap for every board, the same as the laptop's keyd.conf.
//
// LAYOUT_lobre takes 52 keys, the same on every board:
//   12  number row (only the Preonic has one; other boards drop it)
//   36  3x6 block: a left column, the 30 letter keys, a right column
//    4  thumbs: meta, alt, space, altgr
// Each board's keymap.c defines LAYOUT_lobre for its physical layout.
#pragma once

#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _NUMPAD,       // hold tab
    _NUMPAD_ALTGR, // hold altgr in _NUMPAD: letters back over the digits
    _UPPER,        // hold space
    _TABBING,      // space + d/f
    _ARROWING,     // space + h/j/k/l
};

#define ONE_LSFT OSM(MOD_LSFT)
#define ONE_RSFT OSM(MOD_RSFT)
#define ONE_LALT OSM(MOD_LALT)
#define ONE_RALT OSM(MOD_RALT)
#define ONE_LGUI OSM(MOD_LGUI)

#define CTL_ESC LCTL_T(KC_ESC)
#define CTL_ENT RCTL_T(KC_ENT)
#define TAB_NUMPAD LT(_NUMPAD, KC_TAB)

// Hold sends another key, like keyd timeout(): see lobre.c.
#define BSPC_T LT(0, KC_BSPC)
#define AR_LEFT LT(0, KC_LEFT)
#define AR_RGHT LT(0, KC_RGHT)
#define AR_PGDN LT(0, KC_PGDN)
#define AR_PGUP LT(0, KC_PGUP)

enum keycodes {
    SW_DOWN = SAFE_RANGE,
    SW_UP,
    SW_TAB,
    SW_STAB,
};

#define SPC_UP LT(_UPPER, KC_SPC)
#define NUM_0 LT(_NUMPAD_ALTGR, KC_0)

// clang-format off
#define LOBRE_KEYMAPS { \
    [_BASE] = LAYOUT_lobre( \
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, \
        TAB_NUMPAD, KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    BSPC_T,  \
        CTL_ESC, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, CTL_ENT, \
        ONE_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, ONE_RSFT, \
                                   ONE_LGUI, ONE_LALT, SPC_UP,  ONE_RALT \
    ), \
    [_NUMPAD] = LAYOUT_lobre( \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, KC_7,    KC_8,    KC_9,    _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, KC_4,    KC_5,    KC_6,    _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, KC_1,    KC_2,    KC_3,    _______, _______, \
                                   _______, _______, _______, NUM_0 \
    ), \
    [_NUMPAD_ALTGR] = LAYOUT_lobre( \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, KC_U,    KC_I,    KC_O,    _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, KC_J,    KC_K,    KC_L,    _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, KC_M,    KC_COMM, KC_DOT,  _______, _______, \
                                   _______, _______, _______, _______ \
    ), \
    [_UPPER] = LAYOUT_lobre( \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, SW_STAB, SW_TAB,  _______, AR_LEFT, SW_DOWN, SW_UP,   AR_RGHT, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
                                   _______, _______, _______, _______ \
    ), \
    [_TABBING] = LAYOUT_lobre( \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, S(KC_TAB), KC_TAB, _______, KC_LEFT, KC_DOWN, KC_UP,  KC_RGHT, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
                                   _______, _______, _______, _______ \
    ), \
    [_ARROWING] = LAYOUT_lobre( \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
        _______, _______, _______, AR_PGUP, AR_PGDN, _______, AR_LEFT, KC_DOWN, KC_UP,   AR_RGHT, _______, _______, \
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
                                   _______, _______, _______, _______ \
    ), \
}
// clang-format on
