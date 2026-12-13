#include "hippodrome/analog_dpad.h"
#include "test.h"

#include <string.h>

int main(void) {
    hu_analog_dpad s;
    hu_analog_dpad_reset(&s);

    /* the dead centre and a light touch press nothing */
    CHECK_EQ(hu_analog_dpad_update(&s, 0, 0), HU_DPAD_NONE);
    CHECK_EQ(hu_analog_dpad_update(&s, 30, 0), HU_DPAD_NONE);
    CHECK_EQ(hu_analog_dpad_update(&s, 0, -39), HU_DPAD_NONE);

    /* past half way: the four directions (N64 y is up positive) */
    CHECK_EQ(hu_analog_dpad_update(&s, 80, 0), HU_DPAD_RIGHT);
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, -80, 5), HU_DPAD_LEFT);
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, 3, 80), HU_DPAD_UP);
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, 0, -40), HU_DPAD_DOWN);

    /* hysteresis: held down to the release threshold, then let go */
    CHECK_EQ(hu_analog_dpad_update(&s, 0, -30), HU_DPAD_DOWN);
    CHECK_EQ(hu_analog_dpad_update(&s, 0, -27), HU_DPAD_NONE);
    CHECK_EQ(hu_analog_dpad_update(&s, 0, -35), HU_DPAD_NONE); /* not again until past the press threshold */
    CHECK_EQ(hu_analog_dpad_update(&s, 0, -41), HU_DPAD_DOWN);

    /* diagonals hold both directions, as Stadium 2's own converter */
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, 60, 60), HU_DPAD_UP | HU_DPAD_RIGHT);
    CHECK_EQ(hu_analog_dpad_update(&s, -60, -50), HU_DPAD_DOWN | HU_DPAD_LEFT);
    /* a tilt mostly along one axis keeps only that one */
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, 80, 20), HU_DPAD_RIGHT);
    /* turning from right towards up: right is kept down to the release threshold, up joins past the press one */
    CHECK_EQ(hu_analog_dpad_update(&s, 70, 35), HU_DPAD_RIGHT);
    CHECK_EQ(hu_analog_dpad_update(&s, 50, 45), HU_DPAD_RIGHT | HU_DPAD_UP);
    CHECK_EQ(hu_analog_dpad_update(&s, 30, 75), HU_DPAD_RIGHT | HU_DPAD_UP);
    CHECK_EQ(hu_analog_dpad_update(&s, 20, 80), HU_DPAD_UP);
    /* flicked straight across: the other side at once */
    CHECK_EQ(hu_analog_dpad_update(&s, -80, 0), HU_DPAD_LEFT);
    CHECK_EQ(hu_analog_dpad_update(&s, 80, 0), HU_DPAD_RIGHT);

    /* the extremes of the raw range */
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, -128, -128), HU_DPAD_DOWN | HU_DPAD_LEFT);
    CHECK_EQ(hu_analog_dpad_update(&s, 127, -128), HU_DPAD_DOWN | HU_DPAD_RIGHT);

    /* axes: the bits a port keeps for the unclaimed ones */
    CHECK_EQ(hu_dpad_on_axes(0), 0);
    CHECK_EQ(hu_dpad_on_axes(HU_STICK_X), HU_DPAD_LEFT | HU_DPAD_RIGHT);
    CHECK_EQ(hu_dpad_on_axes(HU_STICK_Y), HU_DPAD_UP | HU_DPAD_DOWN);
    CHECK_EQ(hu_dpad_on_axes(HU_STICK_XY), 15);

    /* claims: nothing claimed, both axes fold and LZ is a second Z */
    {
        hu_input_claims c;
        hu_input_read r;
        memset(&c, 0, sizeof c);
        r = hu_input_claims_read(&c);
        CHECK_EQ(r.dpad_axes, HU_STICK_XY);
        CHECK(!r.lz_claimed);
        /* a hue card claims X and LZ: two reads without them, then back */
        hu_stick_claim(&c, HU_STICK_X);
        hu_lz_claim(&c);
        r = hu_input_claims_read(&c);
        CHECK_EQ(r.dpad_axes, HU_STICK_Y);
        CHECK(r.lz_claimed);
        r = hu_input_claims_read(&c);
        CHECK_EQ(r.dpad_axes, HU_STICK_Y);
        CHECK(r.lz_claimed);
        r = hu_input_claims_read(&c);
        CHECK_EQ(r.dpad_axes, HU_STICK_XY);
        CHECK(!r.lz_claimed);
        /* claimed every frame: never back while it keeps claiming */
        for (int i = 0; i < 5; i++) {
            hu_stick_claim(&c, HU_STICK_XY);
            r = hu_input_claims_read(&c);
            CHECK_EQ(r.dpad_axes, 0);
        }
        r = hu_input_claims_read(&c);
        CHECK_EQ(r.dpad_axes, 0); /* the second read of the last claim */
        r = hu_input_claims_read(&c);
        CHECK_EQ(r.dpad_axes, HU_STICK_XY);
    }

    TEST_DONE();
}
