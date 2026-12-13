#include "hippodrome/analog_dpad.h"

void hu_analog_dpad_reset(hu_analog_dpad* s) {
    s->held = HU_DPAD_NONE;
}

/* One axis: `v` along it, `neg` / `pos` its two directions. Held past the release threshold, pressed past the press
 * one; a flick straight across goes to the other side at once. */
static unsigned axis(unsigned held, int v, unsigned neg, unsigned pos) {
    unsigned now = held & (neg | pos);
    if (now == pos && v >= HU_ANALOG_DPAD_RELEASE) {
        return pos;
    }
    if (now == neg && v <= -HU_ANALOG_DPAD_RELEASE) {
        return neg;
    }
    if (v >= HU_ANALOG_DPAD_PRESS) {
        return pos;
    }
    if (v <= -HU_ANALOG_DPAD_PRESS) {
        return neg;
    }
    return HU_DPAD_NONE;
}

unsigned hu_analog_dpad_update(hu_analog_dpad* s, int x, int y) {
    unsigned held = s->held;
    held = axis(held, x, HU_DPAD_LEFT, HU_DPAD_RIGHT) | axis(held, y, HU_DPAD_DOWN, HU_DPAD_UP);
    s->held = (uint8_t)held;
    return held;
}

unsigned hu_dpad_on_axes(int axes) {
    return ((axes & HU_STICK_X) ? (HU_DPAD_LEFT | HU_DPAD_RIGHT) : 0u) |
           ((axes & HU_STICK_Y) ? (HU_DPAD_UP | HU_DPAD_DOWN) : 0u);
}

void hu_stick_claim(hu_input_claims* c, int axes) {
    if (axes & HU_STICK_X) c->stick[0] = HU_CLAIM_READS;
    if (axes & HU_STICK_Y) c->stick[1] = HU_CLAIM_READS;
}

void hu_lz_claim(hu_input_claims* c) {
    c->lz = HU_CLAIM_READS;
}

hu_input_read hu_input_claims_read(hu_input_claims* c) {
    hu_input_read r;
    r.dpad_axes = HU_STICK_XY;
    if (c->stick[0] > 0) {
        c->stick[0]--;
        r.dpad_axes &= (uint8_t)~HU_STICK_X;
    }
    if (c->stick[1] > 0) {
        c->stick[1]--;
        r.dpad_axes &= (uint8_t)~HU_STICK_Y;
    }
    r.lz_claimed = c->lz > 0;
    if (c->lz > 0) {
        c->lz--;
    }
    return r;
}
