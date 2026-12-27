#include "hippodrome/combo_button.h"
#include "test.h"

#include <stdlib.h>
#include <string.h>

#define A HU_N64_A
#define B HU_N64_B
#define L HU_N64_L
#define R HU_N64_R
#define CU HU_N64_CUP
#define CR HU_N64_CRIGHT
#define CD HU_N64_CDOWN
#define CL HU_N64_CLEFT
#define START HU_N64_START
#define Z HU_N64_Z

static uint16_t read_in(hu_combo* s, hu_combo_mode m, hu_combo_context ctx, uint16_t buttons, unsigned face, bool lz) {
    hu_combo_set_context(s, ctx);
    return hu_combo_update(s, m, buttons, face, lz);
}

/* the same on a fresh state (nothing held before: no button keeps an earlier role) */
static uint16_t fresh(hu_combo_mode m, hu_combo_context ctx, uint16_t buttons, unsigned face, bool lz) {
    hu_combo s;
    hu_combo_reset(&s);
    return read_in(&s, m, ctx, buttons, face, lz);
}

int main(void) {
    hu_combo s;
    hu_combo_reset(&s);

    /* Off: nothing changes, anywhere */
    CHECK_EQ(read_in(&s, HU_COMBO_OFF, HU_COMBO_CTX_PICK, A | CU, HU_FACE_SOUTH | HU_FACE_NORTH, true), A | CU);
    CHECK(!hu_combo_active(&s));
    CHECK(!hu_combo_claims_lz(HU_COMBO_OFF, HU_COMBO_CTX_PICK));

    /* Map, a pick menu, LZ held: the face buttons are the C buttons, A / B are not pressed */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, true), CD);
    CHECK(hu_combo_active(&s));
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK, B, HU_FACE_EAST, true), CR);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK, 0, HU_FACE_NORTH, true), CU);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK, 0, HU_FACE_WEST, true), CL);
    /* L and R stay L and R with three Pokémon (and the right stick's C buttons still work) */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, L | R | CL, 0, true), L | R | CL);
    CHECK(!s.wide);
    /* a face button the player also bound to a C button presses only the combo's one, until it is let go */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, CL, HU_FACE_NORTH, true), CU);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, CL, HU_FACE_NORTH, false), CU);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, 0, 0, false), 0);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, CL, HU_FACE_NORTH, false), CL); /* its own again without LZ */
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, CD, HU_FACE_WEST, true), CL);
    /* without LZ (level-triggered): the face buttons are A / B again at once */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, false), A);
    CHECK(!hu_combo_active(&s));
    /* outside a pick menu: nothing changes, even with LZ */
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_BATTLE, A, HU_FACE_SOUTH, true), A);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_NONE, B | CU, HU_FACE_EAST, true), B | CU);
    CHECK(hu_combo_claims_lz(HU_COMBO_MAP, HU_COMBO_CTX_BATTLE)); /* LZ is never Z in a battle */
    CHECK(hu_combo_claims_lz(HU_COMBO_GUARD, HU_COMBO_CTX_BATTLE));
    CHECK(!hu_combo_claims_lz(HU_COMBO_MAP, HU_COMBO_CTX_NONE));
    CHECK(!hu_combo_claims_lz(HU_COMBO_OFF, HU_COMBO_CTX_BATTLE));
    CHECK(hu_combo_claims_lz(HU_COMBO_MAP, HU_COMBO_CTX_PICK));
    CHECK(hu_combo_claims_lz(HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE));

    /* a wide switch menu: B on L, A on R */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, L, 0, true), B);
    CHECK(s.wide && hu_combo_active(&s));
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, R, 0, true), A);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, A | START, HU_FACE_SOUTH, true), CD | L);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, L, 0, false), L); /* L goes back without LZ */

    /* Z is R with LZ held, in both kinds of menu, and Start is L in the wide one (L is B there); in the order queue's menus Z stays Z (it cancels) */
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK, START, 0, true), START);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK, Z, 0, true), R);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, START | Z, 0, true), L | R);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_QUEUE_PICK, Z | START, HU_FACE_NORTH, true), Z | START | CU);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_QUEUE_PICK_WIDE, START, 0, true), L);
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_QUEUE_PICK_WIDE, Z | L | R, 0, true), Z | B | A);
    CHECK(s.wide);
    CHECK_EQ(fresh(HU_COMBO_MAP, HU_COMBO_CTX_PICK, START | Z, 0, false), START | Z); /* not without LZ */
    CHECK(hu_combo_claims_lz(HU_COMBO_MAP, HU_COMBO_CTX_QUEUE_PICK));
    CHECK(hu_combo_claims_lz(HU_COMBO_GUARD, HU_COMBO_CTX_QUEUE_PICK_WIDE));

    /* a button keeps the role it went down with: Start pressed as L stays L when the menu goes (not Start) */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, START, 0, true), L);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_BATTLE, START, 0, true), L);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_BATTLE, START, 0, false), L);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_BATTLE, 0, 0, false), 0);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_BATTLE, START, 0, false), START); /* a new press: Start */
    /* a face button pressed as a C button stays one when LZ is let go first (its A does not show up) */
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, true), CD);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, false), CD);
    CHECK(!hu_combo_active(&s));
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, 0, 0, false), 0);
    /* and A held before LZ stays A (its face button is not a C button) */
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, false), A);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, true), A);
    CHECK(hu_combo_active(&s));
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, A | B, HU_FACE_SOUTH | HU_FACE_EAST, true), A | CR);
    /* L pressed in a wide menu stays B while held */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK_WIDE, L, 0, true), B);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, L, 0, true), B);
    /* Z pressed as R stays R after the pick (no Z press for the turn that starts) */
    hu_combo_reset(&s);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_PICK, Z, HU_FACE_NORTH, true), R | CU);
    CHECK_EQ(read_in(&s, HU_COMBO_MAP, HU_COMBO_CTX_BATTLE, Z, 0, true), R);

    /* LZ: the combo's from the read a battle claims it until it is let go */
    hu_combo_reset(&s);
    CHECK(!hu_combo_lz_claimed(&s, HU_COMBO_MAP, true)); /* before the battle */
    hu_combo_set_context(&s, HU_COMBO_CTX_BATTLE);
    CHECK(hu_combo_lz_claimed(&s, HU_COMBO_MAP, true));
    hu_combo_update(&s, HU_COMBO_MAP, 0, 0, true);
    hu_combo_set_context(&s, HU_COMBO_CTX_PICK);
    CHECK(hu_combo_lz_claimed(&s, HU_COMBO_MAP, true));
    hu_combo_update(&s, HU_COMBO_MAP, 0, 0, true);
    hu_combo_update(&s, HU_COMBO_MAP, 0, 0, true);
    CHECK_EQ(hu_combo_context_now(&s), HU_COMBO_CTX_NONE);
    CHECK(hu_combo_lz_claimed(&s, HU_COMBO_MAP, true)); /* the battle is over, LZ is still held */
    CHECK(!hu_combo_lz_claimed(&s, HU_COMBO_MAP, false));
    CHECK(!hu_combo_lz_claimed(&s, HU_COMBO_MAP, true)); /* pressed again outside a battle: a second Z */
    CHECK(!hu_combo_lz_claimed(&s, HU_COMBO_OFF, true));

    /* a held LZ, R or Z that drops out for up to HU_COMBO_DROPOUT_READS reads stays held in a battle */
    {
        bool lz;
        int i;
        hu_combo_reset(&s);
        for (i = 0; i < 24; i++) { /* up at every other read, then for the longest gap */
            const bool down = i < 12 ? i % 2 == 0 : i % (HU_COMBO_DROPOUT_READS + 1) == 0;
            hu_combo_set_context(&s, HU_COMBO_CTX_PICK);
            lz = down;
            CHECK_EQ(hu_combo_steady(&s, HU_COMBO_MAP, down ? R | A : 0, &lz), down ? R | A : R); /* (A is as it is) */
            CHECK(lz);
            hu_combo_update(&s, HU_COMBO_MAP, 0, 0, lz);
            CHECK(hu_combo_active(&s));
        }
        for (i = 0; i < 6; i++) { /* the last press was at read 20: up for good after the gap */
            hu_combo_set_context(&s, HU_COMBO_CTX_PICK);
            lz = false;
            CHECK_EQ(hu_combo_steady(&s, HU_COMBO_MAP, 0, &lz), 0);
            CHECK(!lz);
            hu_combo_update(&s, HU_COMBO_MAP, 0, 0, lz);
        }
        hu_combo_reset(&s); /* at rest nothing is held */
        hu_combo_set_context(&s, HU_COMBO_CTX_PICK);
        lz = false;
        CHECK_EQ(hu_combo_steady(&s, HU_COMBO_MAP, 0, &lz), 0);
        CHECK(!lz);
        /* not with the combo off, nor outside a battle */
        lz = true;
        CHECK_EQ(hu_combo_steady(&s, HU_COMBO_OFF, R, &lz), R);
        lz = false;
        CHECK_EQ(hu_combo_steady(&s, HU_COMBO_OFF, 0, &lz), 0);
        CHECK(!lz);
        hu_combo_reset(&s);
        lz = true;
        CHECK_EQ(hu_combo_steady(&s, HU_COMBO_MAP, Z, &lz), Z);
        lz = false;
        CHECK_EQ(hu_combo_steady(&s, HU_COMBO_MAP, 0, &lz), 0);
        CHECK(!lz);
    }

    /* Guard: in a battle the C buttons need LZ; the face buttons are not mapped */
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_BATTLE, CU | A, 0, false), A);
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_PICK, CU | CD, 0, false), 0);
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_PICK, CU, 0, true), CU);
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_PICK, A, HU_FACE_SOUTH, true), A);
    CHECK(!hu_combo_active(&s));
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_PICK_WIDE, L, 0, true), L);
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_PICK, START | Z, 0, true), START | Z); /* Guard maps nothing */
    CHECK(hu_combo_claims_lz(HU_COMBO_GUARD, HU_COMBO_CTX_PICK));
    /* outside a battle Guard does nothing */
    CHECK_EQ(read_in(&s, HU_COMBO_GUARD, HU_COMBO_CTX_NONE, CU, 0, false), CU);

    /* contexts: last HU_COMBO_CONTEXT_READS reads, the higher one wins before a read */
    hu_combo_reset(&s);
    CHECK_EQ(hu_combo_context_now(&s), HU_COMBO_CTX_NONE);
    hu_combo_set_context(&s, HU_COMBO_CTX_PICK);
    hu_combo_set_context(&s, HU_COMBO_CTX_BATTLE);
    CHECK_EQ(hu_combo_context_now(&s), HU_COMBO_CTX_PICK);
    CHECK_EQ(hu_combo_update(&s, HU_COMBO_MAP, A, HU_FACE_SOUTH, true), CD);
    CHECK_EQ(hu_combo_update(&s, HU_COMBO_MAP, A, HU_FACE_SOUTH, true), CD); /* the second read still has it */
    CHECK_EQ(hu_combo_update(&s, HU_COMBO_MAP, A, HU_FACE_SOUTH, true), CD); /* then gone, but held as C-Down */
    CHECK_EQ(hu_combo_context_now(&s), HU_COMBO_CTX_NONE);
    CHECK_EQ(hu_combo_update(&s, HU_COMBO_MAP, 0, 0, true), 0);
    CHECK_EQ(hu_combo_update(&s, HU_COMBO_MAP, A, HU_FACE_SOUTH, true), A); /* pressed again outside the menu */
    hu_combo_set_context(&s, HU_COMBO_CTX_BATTLE);
    hu_combo_update(&s, HU_COMBO_MAP, 0, 0, false);
    hu_combo_set_context(&s, HU_COMBO_CTX_PICK_WIDE); /* a new frame: a lower one set before may be replaced */
    CHECK_EQ(hu_combo_context_now(&s), HU_COMBO_CTX_PICK_WIDE);

    /* glyphs: by position, per style */
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_XBOX, CU, false), HU_GLYPH_XBOX_Y);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_XBOX, CD, false), HU_GLYPH_XBOX_A);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_NINTENDO, CR, false), HU_GLYPH_NINTENDO_A);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_NINTENDO, CL, false), HU_GLYPH_NINTENDO_Y);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_PLAYSTATION, CU, false), HU_GLYPH_PS_TRIANGLE);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_PLAYSTATION, CD, true), HU_GLYPH_PS_CROSS);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_C_BUTTON, CU, false), HU_GLYPH_NONE);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_XBOX, A, false), HU_GLYPH_NONE);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_XBOX, A, true), HU_GLYPH_XBOX_RB);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_PLAYSTATION, B, true), HU_GLYPH_PS_L1);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_C_BUTTON, B, true), HU_GLYPH_N64_L);
    CHECK_EQ(hu_combo_glyph_for(HU_GLYPH_STYLE_NINTENDO, R, true), HU_GLYPH_NONE);
    CHECK(hu_glyph_is_shoulder(HU_GLYPH_XBOX_LB));
    CHECK(!hu_glyph_is_shoulder(HU_GLYPH_XBOX_A));

    /* rendering: transparent corners, an opaque middle, every glyph draws something; NONE draws nothing */
    {
        enum { W = 32, H = 28 };
        uint8_t* p = malloc(W * H * 4);
        int g;
        for (g = HU_GLYPH_N64_L; g < HU_GLYPH_COUNT; g++) {
            int i, opaque = 0;
            hu_combo_glyph_render((hu_glyph)g, W, H, p);
            CHECK_EQ(p[3], 0);
            CHECK_EQ(p[((H / 2) * W + W / 2) * 4 + 3], 255);
            for (i = 0; i < W * H; i++) opaque += p[i * 4 + 3] == 255;
            CHECK(opaque > W * H / 3);
        }
        memset(p, 7, W * H * 4);
        hu_combo_glyph_render(HU_GLYPH_NONE, W, H, p);
        CHECK_EQ(p[0] | p[(W * H - 1) * 4 + 3], 0);
        free(p);
    }
    TEST_DONE();
}
