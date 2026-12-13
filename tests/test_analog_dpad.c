#include "hippodrome/analog_dpad.h"
#include "test.h"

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

    /* an exact diagonal from rest goes to the vertical */
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, 50, 50), HU_DPAD_UP);
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, -60, -50), HU_DPAD_LEFT);

    /* turning: right is kept a little past the diagonal, then up takes over */
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, 80, 0), HU_DPAD_RIGHT);
    CHECK_EQ(hu_analog_dpad_update(&s, 60, 60), HU_DPAD_RIGHT);
    CHECK_EQ(hu_analog_dpad_update(&s, 50, 68), HU_DPAD_RIGHT); /* ~54 degrees from the x axis */
    CHECK_EQ(hu_analog_dpad_update(&s, 45, 70), HU_DPAD_UP);
    CHECK_EQ(hu_analog_dpad_update(&s, 60, 60), HU_DPAD_UP);
    /* flicked straight across: left at once */
    CHECK_EQ(hu_analog_dpad_update(&s, 0, 80), HU_DPAD_UP);
    CHECK_EQ(hu_analog_dpad_update(&s, -80, 0), HU_DPAD_LEFT);
    CHECK_EQ(hu_analog_dpad_update(&s, 80, 0), HU_DPAD_RIGHT);

    /* the extremes of the raw range */
    hu_analog_dpad_reset(&s);
    CHECK_EQ(hu_analog_dpad_update(&s, -128, -128), HU_DPAD_DOWN);
    CHECK_EQ(hu_analog_dpad_update(&s, 127, -128), HU_DPAD_DOWN);

    TEST_DONE();
}
