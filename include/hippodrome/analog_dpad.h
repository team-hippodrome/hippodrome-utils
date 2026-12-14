/* Analog stick as D-pad (docs/specs/ANALOG_TO_DIGITAL.md): most of the Stadium games' screens read only the D-pad, so
 * the stick can stand in for it.
 *
 * Two parts:
 *  - hu_analog_dpad_update turns a stick position into D-pad directions, for a game that has no converter of its own
 *    (Stadium Zero, Stadium 1). Each axis works on its own, as Stadium 2's own converter (func_80005F0C) does, so a
 *    tilt along a diagonal holds both of its directions: an axis is pressed once the stick is tilted past
 *    HU_ANALOG_DPAD_PRESS along it and let go below HU_ANALOG_DPAD_RELEASE (no chatter near the threshold). Stadium 2
 *    keeps its own converter (it already has one, turned on per screen) and uses only the claims below.
 *  - hu_input_claims: the screens the spec lists as exceptions read the stick themselves. The code that reads it claims
 *    its axes (hu_stick_claim) every frame it reads them, and the port leaves those axes out of the D-pad. A screen may
 *    claim one axis only (a picker that turns with left / right while up / down still move its menu). The same goes
 *    for LZ (docs/specs/LZ_BUTTON.md): it is a second Z wherever nothing claims it (hu_lz_claim).
 *
 * A claim lasts HU_CLAIM_READS controller reads: the code that claims runs after this frame's read, so the claim covers
 * the next read, and one more in case a frame reads twice. */
#ifndef HIPPODROME_ANALOG_DPAD_H
#define HIPPODROME_ANALOG_DPAD_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* In the N64's raw stick units (OSContPad.stick_x / stick_y, about +-80 at full tilt on a real controller), along one
 * axis. Stadium 2's own converter presses at a dead-zoned 32 (raw 38-39) and has no hysteresis. */
#define HU_ANALOG_DPAD_PRESS 40   /* half way, as the games' own stick-driven menus */
#define HU_ANALOG_DPAD_RELEASE 28 /* hysteresis: a stick resting near the threshold does not chatter */

/* D-pad directions as bits (a diagonal holds two). */
#define HU_DPAD_NONE 0u
#define HU_DPAD_UP 1u
#define HU_DPAD_DOWN 2u
#define HU_DPAD_LEFT 4u
#define HU_DPAD_RIGHT 8u

/* Stick axes, for claims and for hu_dpad_on_axes. */
#define HU_STICK_X 1
#define HU_STICK_Y 2
#define HU_STICK_XY (HU_STICK_X | HU_STICK_Y)

typedef struct hu_analog_dpad {
    uint8_t held; /* HU_DPAD_* bits */
} hu_analog_dpad;

/* Forgets the held directions (a screen that skipped the stick and gives it back). */
void hu_analog_dpad_reset(hu_analog_dpad* s);
/* One controller read: `x` right positive, `y` up positive (the N64's directions). Returns the HU_DPAD_* bits to hold
 * this frame (0 for none); the game sees a press when one changes, as with the real D-pad. */
unsigned hu_analog_dpad_update(hu_analog_dpad* s, int x, int y);
/* The HU_DPAD_* bits that belong to `axes` (HU_STICK_*): AND the update's result with it to leave claimed axes out. */
unsigned hu_dpad_on_axes(int axes);

typedef struct hu_input_claims {
    uint8_t stick[2]; /* reads left in which X (0) / Y (1) are claimed */
    uint8_t lz;       /* reads left in which LZ is claimed */
} hu_input_claims;

#define HU_CLAIM_READS 2

/* What a controller read may do with the stick and LZ, from hu_input_claims_read. */
typedef struct hu_input_read {
    uint8_t dpad_axes; /* HU_STICK_* axes nothing claimed: fold these into the D-pad (when the setting is on) */
    bool lz_claimed;   /* LZ is the claiming screen's: report it to it, and do not add Z */
} hu_input_read;

/* `axes` (HU_STICK_*) read the stick themselves for the next HU_CLAIM_READS reads. Call it every frame they do. */
void hu_stick_claim(hu_input_claims* c, int axes);
/* LZ is the screen's own for the next HU_CLAIM_READS reads (it is not a second Z there). Every frame it wants it. */
void hu_lz_claim(hu_input_claims* c);
/* Once per controller read (not per controller): what is claimed at this read, then counts the claims down. */
hu_input_read hu_input_claims_read(hu_input_claims* c);

#ifdef __cplusplus
}
#endif

#endif
