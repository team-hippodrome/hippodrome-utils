/* Combo button (docs/specs/COMBO_BUTTON.md): on a modern 4-button controller, holding ZL (the port's LZ) in the battle's
 * move and switch menus makes the face buttons the C buttons, so a move or a Pokémon is picked without the right stick.
 *
 * The port feeds every controller read through hu_combo_update, with the N64 buttons the game would see, the physical
 * face buttons by position (HU_FACE_*) and whether LZ is held, and gives the game what it returns. The game side says
 * where the controller is, every frame, with hu_combo_set_context (it lasts HU_COMBO_CONTEXT_READS reads, as the
 * input claims of analog_dpad.h).
 *
 *  - HU_COMBO_MAP: in a pick menu (HU_COMBO_CTX_PICK, HU_COMBO_CTX_PICK_WIDE), while LZ is held (level-triggered:
 *    the mapping follows LZ at every read), North / East / South / West are C-Up / C-Right / C-Down / C-Left; A and B
 *    (the face buttons' own N64 buttons) are not pressed; Z is R (it stays Z in the order queue's menus, where it
 *    cancels the order). In a switch menu for more than three Pokémon (HU_COMBO_CTX_PICK_WIDE: A and B pick party
 *    members there) L is B, R is A and Start is L.
 *  - HU_COMBO_GUARD: anywhere in a battle (HU_COMBO_CTX_BATTLE and the pick menus) the C buttons work only while LZ
 *    is held, so a right stick bound to them cannot pick a move by accident. Guard does not map the face buttons.
 *  In both, LZ is the combo's all through a battle, never a second Z (hu_combo_claims_lz): it neither opens the order
 *  queue nor cancels a queued order.
 *
 * Map is level-triggered on LZ for the buttons pressed while it is held, and a button keeps the role it went down with
 * until it is let go: Start pressed as L (back to the command menu) does not become Start (surrender) when the menu
 * goes, and A held before LZ stays A. LZ itself, held into a battle or down there, stays out of Z until it is let go
 * (hu_combo_lz_claimed), so the screen after a battle does not see a Z press.
 *
 * Some controllers report a held trigger or shoulder button as up at every other read, now and then for up to three:
 * the glyphs and the list R shows then flicker at the frame rate. hu_combo_steady evens that out.
 *
 * The glyphs (hu_combo_glyph_for, hu_combo_glyph_render): while Map's combo is active (hu_combo_active) the menus'
 * icons for the buttons it moved show the buttons that press them now, in the player's choice of style. */
#ifndef HIPPODROME_COMBO_BUTTON_H
#define HIPPODROME_COMBO_BUTTON_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The N64 controller's buttons (OSContPad.button), the same in the three games. */
#define HU_N64_CRIGHT 0x0001u
#define HU_N64_CLEFT 0x0002u
#define HU_N64_CDOWN 0x0004u
#define HU_N64_CUP 0x0008u
#define HU_N64_R 0x0010u
#define HU_N64_L 0x0020u
#define HU_N64_START 0x1000u
#define HU_N64_Z 0x2000u
#define HU_N64_B 0x4000u
#define HU_N64_A 0x8000u
#define HU_N64_C_ALL (HU_N64_CUP | HU_N64_CRIGHT | HU_N64_CDOWN | HU_N64_CLEFT)

/* The face buttons by position (docs/specs/COMBO_BUTTON.md, Terminology), whatever the controller prints on them. */
#define HU_FACE_NORTH 1u /* Triangle, Y (Xbox), X (Nintendo) */
#define HU_FACE_EAST 2u  /* Circle, B, A */
#define HU_FACE_SOUTH 4u /* Cross, A, B */
#define HU_FACE_WEST 8u  /* Square, X, Y */

typedef enum hu_combo_mode {
    HU_COMBO_OFF = 0,
    HU_COMBO_MAP = 1,
    HU_COMBO_GUARD = 2,
} hu_combo_mode;

/* Where the controller is this frame (the game side says so; nothing said = HU_COMBO_CTX_NONE). */
typedef enum hu_combo_context {
    HU_COMBO_CTX_NONE = 0,      /* not in a battle */
    HU_COMBO_CTX_BATTLE = 1,    /* in a battle, not picking a move or a Pokémon (Guard keeps the C buttons for LZ) */
    HU_COMBO_CTX_PICK = 2,      /* the move menu, or a switch menu for three Pokémon or fewer (the order queue's too) */
    HU_COMBO_CTX_PICK_WIDE = 3, /* a switch menu for more than three: A and B pick party members, so L is B, R is A */
    HU_COMBO_CTX_QUEUE_PICK = 4,      /* the order queue's HU_COMBO_CTX_PICK (Z keeps cancelling the order there) */
    HU_COMBO_CTX_QUEUE_PICK_WIDE = 5, /* and its HU_COMBO_CTX_PICK_WIDE */
} hu_combo_context;

/* A context lasts this many controller reads after it is set (the code that sets it runs after the frame's read). */
#define HU_COMBO_CONTEXT_READS 2
/* hu_combo_steady: a held LZ, R or Z may be up for this many reads in a row and still counts as held. */
#define HU_COMBO_DROPOUT_READS 3

/* One controller's combo state. Zero it (or hu_combo_reset) to start. */
typedef struct hu_combo {
    uint8_t context;       /* hu_combo_context set for the next reads */
    uint8_t context_reads; /* reads left for it */
    uint8_t active;        /* the last read: Map's combo was on (a pick menu, LZ held) */
    uint8_t wide;          /* and the menu was HU_COMBO_CTX_PICK_WIDE */
    uint8_t lz_combo;      /* LZ has been the combo's since it went down or the battle came (hu_combo_lz_claimed) */
    uint16_t held_before[HU_COMBO_DROPOUT_READS]; /* hu_combo_steady: what was held at the last reads */
    uint16_t held_last;    /* the buttons the combo moves (face buttons, A, B, L, R, Start, Z) held at the last read */
    uint16_t combo_held;   /* of those, the ones that went down while the combo was on: still in its role */
    uint16_t combo_out[10]; /* and what each of them presses in it */
} hu_combo;

void hu_combo_reset(hu_combo* s);
/* The controller is in `context` for the next HU_COMBO_CONTEXT_READS reads. Call it every frame it is; with two
 * calls before a read the higher context wins (a pick menu over the battle around it). */
void hu_combo_set_context(hu_combo* s, hu_combo_context context);
/* The context of the next read (what hu_combo_update will use), without counting it down. */
hu_combo_context hu_combo_context_now(const hu_combo* s);
/* Once per read, before hu_combo_lz_claimed and hu_combo_update: `buttons` and `*lz` as the controller reports them.
 * With Map or Guard on, in a battle, LZ, R and Z are let go only once they have been up for more than
 * HU_COMBO_DROPOUT_READS reads in a row. Returns the buttons and sets `*lz` so. The buttons that pick are left alone:
 * they may be tapped fast. */
uint16_t hu_combo_steady(hu_combo* s, hu_combo_mode mode, uint16_t buttons, bool* lz);
/* One controller read: `buttons` the N64 buttons from the player's bindings (LZ already taken out), `face` the
 * HU_FACE_* held, `lz` LZ held. Returns the N64 buttons the game reads, and counts the context down. With
 * HU_COMBO_OFF it returns `buttons` unchanged. */
uint16_t hu_combo_update(hu_combo* s, hu_combo_mode mode, uint16_t buttons, unsigned face, bool lz);
/* After hu_combo_update: Map's combo is on for this read (a pick menu, LZ held). The menus' glyphs follow it. */
bool hu_combo_active(const hu_combo* s);
/* LZ belongs to the combo (Map or Guard) in `context`: it is not a second Z there, for a port whose LZ is one elsewhere. */
bool hu_combo_claims_lz(hu_combo_mode mode, hu_combo_context context);
/* Once per read, before hu_combo_update: LZ (`lz` held) is the combo's at this read. It is from the first read the
 * next read's context claims it (hu_combo_claims_lz) until it is let go, whatever the context does meanwhile. */
bool hu_combo_lz_claimed(hu_combo* s, hu_combo_mode mode, bool lz);

/* ---- Glyphs ---------------------------------------------------------------------------------------------------- */

typedef enum hu_glyph_style {
    HU_GLYPH_STYLE_C_BUTTON = 0, /* the game's own icons (only L / R are new, on the A / B of a wide switch menu) */
    HU_GLYPH_STYLE_NINTENDO = 1,
    HU_GLYPH_STYLE_XBOX = 2,
    HU_GLYPH_STYLE_PLAYSTATION = 3,
    HU_GLYPH_STYLE_COUNT
} hu_glyph_style;

typedef enum hu_glyph {
    HU_GLYPH_NONE = 0, /* keep the game's own icon */
    HU_GLYPH_N64_L,
    HU_GLYPH_N64_R,
    HU_GLYPH_NINTENDO_A, /* (east) */
    HU_GLYPH_NINTENDO_B, /* (south) */
    HU_GLYPH_NINTENDO_X, /* (north) */
    HU_GLYPH_NINTENDO_Y, /* (west) */
    HU_GLYPH_NINTENDO_L,
    HU_GLYPH_NINTENDO_R,
    HU_GLYPH_XBOX_A,
    HU_GLYPH_XBOX_B,
    HU_GLYPH_XBOX_X,
    HU_GLYPH_XBOX_Y,
    HU_GLYPH_XBOX_LB,
    HU_GLYPH_XBOX_RB,
    HU_GLYPH_PS_CROSS,
    HU_GLYPH_PS_CIRCLE,
    HU_GLYPH_PS_SQUARE,
    HU_GLYPH_PS_TRIANGLE,
    HU_GLYPH_PS_L1,
    HU_GLYPH_PS_R1,
    HU_GLYPH_COUNT
} hu_glyph;

/* The glyph to draw on a menu icon for N64 button `n64` (one HU_N64_* bit) while the combo is active, in `style`:
 * the C buttons show the face buttons that press them; in a wide switch menu (`wide`) A and B show R and L.
 * HU_GLYPH_NONE: keep the game's icon (a button the combo did not move, or the C buttons in the C-button style). */
hu_glyph hu_combo_glyph_for(hu_glyph_style style, uint16_t n64, bool wide);
/* A shoulder button's glyph is a rounded bar, a face button's a disc. */
bool hu_glyph_is_shoulder(hu_glyph g);
/* Draws glyph `g` into `rgba` (`w` x `h` pixels, 4 bytes each: R, G, B, A, straight alpha, rows top first), centred,
 * as big as fits: a disc for a face button, a bar for a shoulder one, each with its label. Antialiased; render it
 * at a few times the size it is shown for a sharp picture. HU_GLYPH_NONE leaves it transparent. */
void hu_combo_glyph_render(hu_glyph g, int w, int h, uint8_t* rgba);

#ifdef __cplusplus
}
#endif

#endif
