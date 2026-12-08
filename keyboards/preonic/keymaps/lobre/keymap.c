#include "lobre.h"

// Preonic grid: space on the two middle bottom keys,
// plus ctrl bottom left and arrows bottom right (same on every layer).
// clang-format off
#define LAYOUT_lobre( \
    n0, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, \
    a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, \
    b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, \
    c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, \
                    t0, t1, t2, t3 \
) LAYOUT_ortho_5x12( \
    n0, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, \
    a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, \
    b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, \
    c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, \
    KC_LCTL, XXXXXXX, XXXXXXX, t0, t1, t2, t2, t3, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT \
)
// clang-format on

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = LOBRE_KEYMAPS;
