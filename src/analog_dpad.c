#include "hippodrome/analog_dpad.h"

static int iabs(int v) {
    return v < 0 ? -v : v;
}

void hu_analog_dpad_reset(hu_analog_dpad* s) {
    s->held = HU_DPAD_NONE;
}

/* The direction the stick points at most (ties go to the vertical one, which menus use most). */
static enum hu_dpad_dir dominant(int x, int y) {
    if (iabs(y) >= iabs(x)) {
        return y > 0 ? HU_DPAD_UP : HU_DPAD_DOWN;
    }
    return x > 0 ? HU_DPAD_RIGHT : HU_DPAD_LEFT;
}

/* True while the stick still points `dir`'s way: on its side of the centre and within about 55 degrees of its axis
 * (the 45 degree diagonal plus a margin), so turning slightly past a diagonal keeps the held direction. */
static int still_points(enum hu_dpad_dir dir, int x, int y) {
    int along, across;
    switch (dir) {
        case HU_DPAD_UP: along = y; across = x; break;
        case HU_DPAD_DOWN: along = -y; across = x; break;
        case HU_DPAD_LEFT: along = -x; across = y; break;
        case HU_DPAD_RIGHT: along = x; across = y; break;
        default: return 0;
    }
    return along > 0 && along * 10 >= iabs(across) * 7; /* tan(55 deg) ~ 1.43 = 10 / 7 */
}

enum hu_dpad_dir hu_analog_dpad_update(hu_analog_dpad* s, int x, int y) {
    long mag2 = (long)x * x + (long)y * y;
    if (s->held != HU_DPAD_NONE) {
        if (mag2 < (long)HU_ANALOG_DPAD_RELEASE * HU_ANALOG_DPAD_RELEASE) {
            s->held = HU_DPAD_NONE;
        } else if (!still_points((enum hu_dpad_dir)s->held, x, y)) {
            s->held = (uint8_t)dominant(x, y);
        }
    } else if (mag2 >= (long)HU_ANALOG_DPAD_PRESS * HU_ANALOG_DPAD_PRESS) {
        s->held = (uint8_t)dominant(x, y);
    }
    return (enum hu_dpad_dir)s->held;
}
