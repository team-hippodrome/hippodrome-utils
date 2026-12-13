/* Analog stick as D-pad (docs/specs/ANALOG_TO_DIGITAL.md): most of the Stadium games' screens read only the D-pad, so
 * the stick can stand in for it. This turns a stick position into one D-pad direction at a time, the way a thumb means
 * it: a direction is pressed once the stick is tilted past HU_ANALOG_DPAD_PRESS and let go below
 * HU_ANALOG_DPAD_RELEASE, and a held direction is kept until the stick has clearly turned to another one (no flicker
 * at the diagonals, no diagonals at all). The port ORs the direction into the game's D-pad bits and leaves the stick
 * itself as it was; the screens the spec lists as exceptions skip the update. */
#ifndef HIPPODROME_ANALOG_DPAD_H
#define HIPPODROME_ANALOG_DPAD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* In the N64's raw stick units (OSContPad.stick_x / stick_y, about +-80 at full tilt on a real controller). */
#define HU_ANALOG_DPAD_PRESS 40   /* half way, as the games' own stick-driven menus */
#define HU_ANALOG_DPAD_RELEASE 28 /* hysteresis: a stick resting near the threshold does not chatter */

enum hu_dpad_dir {
    HU_DPAD_NONE = 0,
    HU_DPAD_UP,
    HU_DPAD_DOWN,
    HU_DPAD_LEFT,
    HU_DPAD_RIGHT,
};

typedef struct hu_analog_dpad {
    uint8_t held; /* enum hu_dpad_dir */
} hu_analog_dpad;

/* Forgets the held direction (a screen that skipped the stick and gives it back). */
void hu_analog_dpad_reset(hu_analog_dpad* s);
/* One controller read: `x` right positive, `y` up positive (the N64's directions). Returns the direction to hold this
 * frame (HU_DPAD_NONE for none); the game sees a press when it changes, as with the real D-pad. */
enum hu_dpad_dir hu_analog_dpad_update(hu_analog_dpad* s, int x, int y);

#ifdef __cplusplus
}
#endif

#endif
