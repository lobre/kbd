#pragma once

// Pimoroni trackball. holykeebs' firmware scales its movement by 1.5
// (github.com/holykeebs/qmk-userspace, users/holykeebs/holykeebs.c);
// the QMK driver's default scale is 5, so 5 * 1.5.
#define PIMORONI_TRACKBALL_SCALE 8
