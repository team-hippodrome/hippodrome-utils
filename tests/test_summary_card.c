#include "hippodrome/summary_card.h"
#include "test.h"

int main(void) {
    hu_side s;
    const uint16_t moves[4] = { 85, 86, 98, 0 };

    /* A COM side: 6 shown, 3 brought, moves revealed as used. */
    hu_side_init(&s, 6, 3, HU_REVEAL_AS_USED);
    for (int i = 0; i < 6; i++) {
        hu_side_set_mon(&s, i, (uint8_t)(25 + i), 50, 100, 100, moves, 90, 0);
    }
    CHECK_EQ(hu_card_get_state(&s.cards[0]), HU_CARD_UNKNOWN);
    CHECK_EQ(s.cards[0].speed.min, 95);
    CHECK_EQ(s.cards[0].speed.max, 141);
    CHECK(!hu_card_move_visible(&s.cards[0], 0));

    hu_side_send_out(&s, 2);
    CHECK_EQ(hu_card_get_state(&s.cards[2]), HU_CARD_PICKED);
    CHECK(s.cards[2].flags & HU_CARD_F_ACTIVE);
    hu_side_move_used(&s, 2, 1);
    CHECK(hu_card_move_visible(&s.cards[2], 1));
    CHECK(!hu_card_move_visible(&s.cards[2], 0));
    CHECK(!hu_card_move_visible(&s.cards[2], 3)); /* empty slot never shows */
    CHECK(hu_side_reveal_move(&s, 2, 98));
    CHECK(hu_card_move_visible(&s.cards[2], 2));
    CHECK(!hu_side_reveal_move(&s, 2, 1)); /* not in the moveset */
    const uint16_t custom[4] = { 300, 0, 0, 0 }; /* a modded move id past 255 */
    hu_side_set_mon(&s, 1, 25, 50, 100, 100, custom, 90, 0);
    CHECK(hu_side_reveal_move(&s, 1, 300));
    CHECK(hu_card_move_visible(&s.cards[1], 0));

    hu_side_send_out(&s, 4);
    CHECK(!(s.cards[2].flags & HU_CARD_F_ACTIVE));
    CHECK_EQ(hu_card_get_state(&s.cards[0]), HU_CARD_UNKNOWN);
    hu_side_send_out(&s, 5);
    /* all three brought are known: the rest are Not Picked */
    CHECK_EQ(hu_card_get_state(&s.cards[0]), HU_CARD_NOT_PICKED);
    CHECK_EQ(hu_card_get_state(&s.cards[1]), HU_CARD_NOT_PICKED);
    CHECK_EQ(hu_card_get_state(&s.cards[3]), HU_CARD_NOT_PICKED);

    hu_side_set_status(&s, 5, HU_STATUS_PARALYSIS);
    CHECK_EQ(hu_card_get_state(&s.cards[5]), HU_CARD_STATUSED);
    hu_model_look look = hu_card_model_look(&s.cards[5], 30);
    CHECK_EQ(look.anim, HU_ANIM_IDLE);
    CHECK(look.anim_speed == 0.5f);
    CHECK_EQ(look.tint.r, 248);
    hu_side_set_status(&s, 5, HU_STATUS_SLEEP);
    CHECK_EQ(hu_card_model_look(&s.cards[5], 30).anim, HU_ANIM_SLEEP);
    hu_side_set_status(&s, 5, HU_STATUS_FREEZE);
    CHECK_EQ(hu_card_model_look(&s.cards[5], 30).anim, HU_ANIM_FROZEN);

    look = hu_card_model_look(&s.cards[0], 30);
    CHECK_EQ(look.anim, HU_ANIM_HOLD);
    CHECK(look.tint_amount > 0.5f);
    hu_side tmp;
    hu_side_init(&tmp, 6, 3, HU_REVEAL_AS_USED);
    hu_side_set_mon(&tmp, 0, 25, 50, 100, 100, moves, 90, 0);
    look = hu_card_model_look(&tmp.cards[0], 30);
    CHECK_EQ(look.anim, HU_ANIM_IDLE);
    CHECK(look.tint_amount > 0.0f && look.tint_amount < 0.5f);

    /* Fainting: animation for 30 frames, then held grey; status no longer matters. */
    hu_side_faint(&s, 5);
    CHECK_EQ(hu_card_get_state(&s.cards[5]), HU_CARD_FAINTED);
    CHECK_EQ(s.cards[5].hp, 0);
    look = hu_card_model_look(&s.cards[5], 30);
    CHECK_EQ(look.anim, HU_ANIM_FAINT);
    CHECK(!look.faint_done);
    for (int f = 0; f < 30; f++) hu_side_tick(&s);
    look = hu_card_model_look(&s.cards[5], 30);
    CHECK(look.faint_done);
    CHECK(look.anim_speed == 0.0f);

    /* Transform: model and speed follow the target until withdrawn; substitute changes nothing on the model. */
    hu_speed_range copied = { 120, 120 };
    hu_side_transform(&s, 4, 150, copied);
    CHECK(s.cards[4].flags & HU_CARD_F_TRANSFORMED);
    CHECK_EQ(s.cards[4].model_species, 150);
    CHECK_EQ(hu_card_shown_speed(&s.cards[4]).min, 120);
    CHECK_EQ(s.cards[4].speed.min, 95); /* the saved estimate is untouched */
    hu_side_set_substitute(&s, 4, true);
    CHECK_EQ(s.cards[4].model_species, 150);
    hu_side_withdraw(&s, 4);
    CHECK_EQ(s.cards[4].model_species, 29);
    CHECK(!(s.cards[4].flags & HU_CARD_F_SUBSTITUTE));
    CHECK(!(s.cards[4].flags & HU_CARD_F_TRANSFORMED));
    CHECK_EQ(hu_card_shown_speed(&s.cards[4]).min, 95);

    /* An unchanged model species does not mean the card is untransformed. */
    const hu_speed_range same_species = { 102, 117 };
    hu_side_transform(&s, 4, 29, same_species);
    CHECK_EQ(s.cards[4].model_species, s.cards[4].species);
    CHECK(s.cards[4].flags & HU_CARD_F_TRANSFORMED);
    CHECK_EQ(hu_card_shown_speed(&s.cards[4]).min, 102);
    CHECK_EQ(hu_card_shown_speed(&s.cards[4]).max, 117);
    hu_side_set_mon(&s, 4, 132, 50, 100, 100, moves, 48, 99);
    CHECK_EQ(s.cards[4].model_species, 132);
    CHECK(!(s.cards[4].flags & HU_CARD_F_TRANSFORMED));
    CHECK_EQ(hu_card_shown_speed(&s.cards[4]).min, 99);
    CHECK_EQ(hu_card_shown_speed(&s.cards[4]).max, 99);

    /* The viewer's own side: everything shown, exact speed, picks known. */
    hu_side me;
    hu_side_init(&me, 6, 3, HU_REVEAL_ALL);
    hu_side_set_mon(&me, 0, 25, 50, 100, 100, moves, 90, 120);
    CHECK(hu_card_move_visible(&me.cards[0], 0));
    CHECK(hu_speed_is_exact(me.cards[0].speed));
    hu_side_set_picked(&me, 0x5);
    CHECK_EQ(hu_card_get_state(&me.cards[0]), HU_CARD_PICKED);
    CHECK_EQ(hu_card_get_state(&me.cards[1]), HU_CARD_NOT_PICKED);
    hu_side_unpick(&me, 0);
    CHECK_EQ(hu_card_get_state(&me.cards[0]), HU_CARD_UNKNOWN);
    CHECK_EQ(hu_card_get_state(&me.cards[1]), HU_CARD_NOT_PICKED); /* explicitly known, not inferred */
    hu_side_send_out(&me, 2);
    hu_side_set_picked(&me, 0);
    CHECK_EQ(hu_card_get_state(&me.cards[2]), HU_CARD_PICKED); /* a mask cannot erase battle evidence */

    /* Order selection fills up only on the last pick, and can be edited before a send-out. */
    hu_side order;
    hu_side_init_order_select(&order, 6, 3, HU_REVEAL_ALL);
    for (int i = 0; i < 6; i++) {
        hu_side_set_mon(&order, i, (uint8_t)(25 + i), 50, 100, 100, moves, 90, 120);
        CHECK_EQ(hu_card_get_state(&order.cards[i]), HU_CARD_UNKNOWN);
    }
    hu_side_pick(&order, -1);
    hu_side_pick(&order, 6);
    hu_side_pick(&order, 3);
    hu_side_pick(&order, 3);
    hu_side_pick(&order, 1);
    CHECK_EQ(hu_card_get_state(&order.cards[3]), HU_CARD_PICKED);
    CHECK_EQ(hu_card_get_state(&order.cards[1]), HU_CARD_PICKED);
    CHECK_EQ(hu_card_get_state(&order.cards[2]), HU_CARD_UNKNOWN);
    hu_side_pick(&order, 4);
    hu_side_pick(&order, 2);
    hu_side_unpick(&order, 2); /* cannot undo a pick that wasn't made */
    CHECK_EQ(hu_card_get_state(&order.cards[4]), HU_CARD_PICKED);
    CHECK_EQ(hu_card_get_state(&order.cards[2]), HU_CARD_NOT_PICKED);
    hu_side_unpick(&order, 1);
    CHECK_EQ(hu_card_get_state(&order.cards[1]), HU_CARD_UNKNOWN);
    CHECK_EQ(hu_card_get_state(&order.cards[2]), HU_CARD_UNKNOWN);
    CHECK_EQ(hu_card_get_state(&order.cards[3]), HU_CARD_PICKED);
    hu_side_pick(&order, 2);
    CHECK_EQ(hu_card_get_state(&order.cards[2]), HU_CARD_PICKED);
    CHECK_EQ(hu_card_get_state(&order.cards[1]), HU_CARD_NOT_PICKED);

    /* Send-outs are permanent even after withdrawal; inferred exclusions are retained. */
    hu_side_send_out(&order, 3);
    hu_side_send_out(&order, 4);
    hu_side_unpick(&order, 3);
    hu_side_unpick(&order, 2);
    CHECK_EQ(hu_card_get_state(&order.cards[3]), HU_CARD_PICKED);
    CHECK(!(order.cards[3].flags & HU_CARD_F_ACTIVE));
    CHECK_EQ(hu_card_get_state(&order.cards[2]), HU_CARD_UNKNOWN);
    CHECK_EQ(hu_card_get_state(&order.cards[1]), HU_CARD_NOT_PICKED);

    /* Whole-party battles have no unknowns, but selecting their order still starts Unknown. */
    hu_side all;
    hu_side_init(&all, 3, 3, HU_REVEAL_AS_USED);
    hu_side_set_mon(&all, 0, 25, 50, 100, 100, moves, 90, 0);
    CHECK_EQ(hu_card_get_state(&all.cards[0]), HU_CARD_PICKED);
    hu_side_init_order_select(&all, 3, 3, HU_REVEAL_ALL);
    hu_side_set_mon(&all, 0, 25, 50, 100, 100, moves, 90, 120);
    CHECK_EQ(hu_card_get_state(&all.cards[0]), HU_CARD_UNKNOWN);
    hu_side_pick(&all, 0);
    CHECK_EQ(hu_card_get_state(&all.cards[0]), HU_CARD_PICKED);
    CHECK_EQ(hu_card_get_state(&all.cards[1]), HU_CARD_UNKNOWN);

    /* HP bar: GB colour bands. */
    CHECK_EQ(hu_hp_band_of(100, 100), HU_HP_GREEN);
    CHECK_EQ(hu_hp_band_of(57, 100), HU_HP_GREEN);  /* 27/48 */
    CHECK_EQ(hu_hp_band_of(55, 100), HU_HP_YELLOW); /* 26/48 */
    CHECK_EQ(hu_hp_band_of(21, 100), HU_HP_YELLOW); /* 10/48 */
    CHECK_EQ(hu_hp_band_of(20, 100), HU_HP_RED);
    CHECK_EQ(hu_hp_fill(1, 999, 48), 1);
    CHECK_EQ(hu_hp_fill(0, 999, 48), 0);
    CHECK_EQ(hu_hp_fill(50, 100, 48), 24);

    /* Type colours: unknown ids fall back to ???, text colours are lighter. */
    CHECK_EQ(hu_type_color(HU_TYPE_FIRE).r, 240);
    CHECK_EQ(hu_type_color((hu_type)200).g, hu_type_color(HU_TYPE_UNKNOWN).g);
    CHECK(hu_type_text_color(HU_TYPE_DRAGON).r > hu_type_color(HU_TYPE_DRAGON).r);

    /* Held item: cleared when a party Pokemon is set. */
    {
        hu_side it;
        const uint16_t mv[HU_CARD_MOVES] = { 1, 2, 3, 4 };
        hu_side_init(&it, 1, 1, HU_REVEAL_ALL);
        it.cards[0].item = 146;
        hu_side_set_mon(&it, 0, 25, 50, 100, 100, mv, 90, 0);
        CHECK_EQ(it.cards[0].item, 0);
    }

    /* Fitting a name into its line. */
    {
        hu_text_fit f = hu_text_fit_line(90, 100, 1, 10, 10, 0);
        CHECK_EQ(f.kind, HU_FIT_NONE);
        f = hu_text_fit_line(104, 100, 2, 10, 10, 0); /* 4 over, 2 spaces of 10: each 2 narrower */
        CHECK_EQ(f.kind, HU_FIT_SPACES);
        CHECK(f.space_trim > 1.99f && f.space_trim < 2.01f);
        f = hu_text_fit_line(108, 100, 1, 10, 10, 0); /* more than half the spaces: shrinks */
        CHECK_EQ(f.kind, HU_FIT_SCALE);
        CHECK(f.scale > 0.925f && f.scale < 0.926f);
        f = hu_text_fit_line(140, 100, 3, 10, 10, 0.5); /* 40 over: scrolls 2 s each way after 0.75 s */
        CHECK_EQ(f.kind, HU_FIT_SCROLL);
        CHECK(f.offset == 0);
        f = hu_text_fit_line(140, 100, 3, 10, 10, 0.75 + 1.0);
        CHECK(f.offset > 19.99f && f.offset < 20.01f);
        f = hu_text_fit_line(140, 100, 3, 10, 10, 2.75 + 0.5); /* resting at the end */
        CHECK(f.offset > 39.99f);
        f = hu_text_fit_line(140, 100, 3, 10, 10, 2.75 + 0.75 + 1.0); /* half way back */
        CHECK(f.offset > 19.99f && f.offset < 20.01f);
    }
    TEST_DONE();
}
