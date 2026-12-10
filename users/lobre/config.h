// Timings from keyd.conf.
#pragma once

// Space's delay in keyd, for every tap-hold key. lobre.c tunes the others.
#define TAPPING_TERM 150
#define TAPPING_TERM_PER_KEY
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Tap then hold is a hold, except where lobre.c repeats the tap.
#define QUICK_TAP_TERM_PER_KEY

// A pending one-shot expires after 1 s, like keyd's oneshot_timeout.
#define ONESHOT_TIMEOUT 1000
