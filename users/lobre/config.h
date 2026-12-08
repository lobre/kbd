// Timings from keyd.conf.
#pragma once

// Space's delay in keyd, used by every tap-hold key (see lobre.c for the others).
#define TAPPING_TERM 150
#define TAPPING_TERM_PER_KEY
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Tap then hold is a hold, never a repeated tap.
#define QUICK_TAP_TERM 0

// A pending one-shot modifier expires after 1s.
#define ONESHOT_TIMEOUT 1000
