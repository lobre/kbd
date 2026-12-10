#include "lobre.h"

// Reviung41: no number row, thumbs are meta alt [space] altgr, last one unused.
// clang-format off
#define LAYOUT_lobre( \
    n0, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, \
    a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, \
    b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, \
    c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, \
                    t0, t1, t2, t3 \
) LAYOUT( \
    a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, \
    b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, \
    c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, \
                    t0, t1, t2, t3, XXXXXXX \
)
// clang-format on

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = LOBRE_KEYMAPS;

// The trackball's LED shows what the keyboard can't otherwise show, most
// important first: capslock red, numpad blue, arrowing/tabbing green, a
// pending one-shot modifier white, off when nothing is going on.
#define BALL_LIGHT 48

void housekeeping_task_user(void) {
    static uint32_t last = UINT32_MAX;
    uint8_t         r = 0, g = 0, b = 0, w = 0;

    if (host_keyboard_led_state().caps_lock) {
        r = BALL_LIGHT;
    } else if (layer_state_cmp(layer_state, _NUMPAD) || layer_state_cmp(layer_state, _NUMPAD_ALTGR)) {
        b = BALL_LIGHT;
    } else if (layer_state_cmp(layer_state, _UPPER) || layer_state_cmp(layer_state, _ARROWING) || layer_state_cmp(layer_state, _TABBING)) {
        g = BALL_LIGHT;
    } else if (get_oneshot_mods()) {
        w = BALL_LIGHT;
    }

    uint32_t color = (uint32_t)r << 24 | (uint32_t)g << 16 | b << 8 | w;
    if (color != last) { // the LED is on I2C: only write when it changes
        last = color;
        pimoroni_trackball_set_rgbw(r, g, b, w);
    }
}
