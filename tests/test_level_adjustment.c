#include "hippodrome/level_adjustment.h"
#include "hippodrome/pokemon_ids.h"
#include "test.h"

enum { SLAM = HU_MOVE_SLAM, WING_ATTACK = HU_MOVE_WING_ATTACK, TACKLE = HU_MOVE_TACKLE, BODY_SLAM = HU_MOVE_BODY_SLAM,
       FLAMETHROWER = HU_MOVE_FLAMETHROWER, SURF = HU_MOVE_SURF, FIRE_SPIN = HU_MOVE_FIRE_SPIN,
       THUNDERSHOCK = HU_MOVE_THUNDERSHOCK, THUNDER = HU_MOVE_THUNDER, AGILITY = HU_MOVE_AGILITY,
       QUICK_ATTACK = HU_MOVE_QUICK_ATTACK, HARDEN = HU_MOVE_HARDEN, SLASH = HU_MOVE_SLASH };
enum { CHARIZARD = HU_SPECIES_CHARIZARD, PIKACHU = HU_SPECIES_PIKACHU, POLIWAG = HU_SPECIES_POLIWAG, GOLEM = HU_SPECIES_GOLEM,
       SNORLAX = HU_SPECIES_SNORLAX, DRAGONITE = HU_SPECIES_DRAGONITE, CELEBI = HU_SPECIES_CELEBI };

int main(void) {
    const hu_la_rules l30 = { 1, 30, 0, 3, true };     /* Stadium Zero L1-30 */
    const hu_la_rules l50 = { 50, 55, 155, 3, true };  /* Lv. 50-55, three add up to 155 at most */
    const hu_la_rules l50w = { 50, 55, 155, 3, false };
    hu_la_result r;
    uint8_t moves[4] = { 0 };

    /* the spec's table, with and without Japanese Blue's trades */
    CHECK_EQ(hu_la_min_obtainable_level(PIKACHU, false), 3);
    CHECK_EQ(hu_la_min_obtainable_level(POLIWAG, false), 3);
    CHECK_EQ(hu_la_min_obtainable_level(POLIWAG, true), 2);
    CHECK_EQ(hu_la_min_obtainable_level(GOLEM, true), 15);
    CHECK_EQ(hu_la_min_obtainable_level(GOLEM, false), 23);
    CHECK_EQ(hu_la_min_obtainable_level(DRAGONITE, true), 55);
    CHECK_EQ(hu_la_min_obtainable_level(CELEBI, false), 30);
    CHECK_EQ(hu_la_min_obtainable_level(0, false), 0);
    CHECK_EQ(hu_la_min_obtainable_level(252, false), 0);

    /* moves: lowest level-up level over the games and pre-evolutions; any-level moves give 0 */
    CHECK_EQ(hu_la_move_min_level(PIKACHU, AGILITY), 33);
    CHECK_EQ(hu_la_move_min_level(PIKACHU, SLAM), 20);      /* Pichu never learns it: no egg route */
    CHECK_EQ(hu_la_move_min_level(PIKACHU, THUNDERSHOCK), 1);
    CHECK_EQ(hu_la_move_min_level(PIKACHU, THUNDER), 0);    /* TM25 */
    CHECK_EQ(hu_la_move_min_level(PIKACHU, SURF), 0);       /* event move: never learnt by level-up */
    CHECK_EQ(hu_la_move_min_level(SNORLAX, BODY_SLAM), 0);  /* level-up at 35, but also TM08 */
    CHECK_EQ(hu_la_move_min_level(SNORLAX, HARDEN), 41);
    CHECK_EQ(hu_la_move_min_level(CHARIZARD, FLAMETHROWER), 0); /* Crystal's move tutor */
    CHECK_EQ(hu_la_move_min_level(CHARIZARD, SLASH), 5);    /* a Gen II egg: Charmander learns it by level-up */
    CHECK_EQ(hu_la_move_min_level(CHARIZARD, FIRE_SPIN), 5);
    CHECK_EQ(hu_la_move_min_level(DRAGONITE, SLAM), 5);
    CHECK_EQ(hu_la_move_min_level(DRAGONITE, WING_ATTACK), 55);
    CHECK_EQ(hu_la_move_min_level(0, TACKLE), 0);
    /* legality query: -1 never, 0 any level, else the level */
    CHECK_EQ(hu_la_move_legal_level(PIKACHU, SURF), -1);
    CHECK_EQ(hu_la_move_legal_level(PIKACHU, THUNDER), 0);
    CHECK_EQ(hu_la_move_legal_level(PIKACHU, AGILITY), 33);
    CHECK_EQ(hu_la_move_legal_level(SNORLAX, HARDEN), 41);
    CHECK_EQ(hu_la_move_legal_level(SNORLAX, FLAMETHROWER), 0); /* Crystal's tutor */
    CHECK_EQ(hu_la_move_legal_level(SNORLAX, SLASH), -1);
    CHECK_EQ(hu_la_move_legal_level(0, TACKLE), -1);

    /* targets */
    CHECK_EQ(hu_la_level_down_target(&l30, PIKACHU), 30);
    CHECK_EQ(hu_la_level_down_target(&l50, PIKACHU), 51);   /* 155 / 3 */
    CHECK_EQ(hu_la_level_down_target(&l50, DRAGONITE), 55); /* its minimum */
    CHECK_EQ(hu_la_level_down_target(&l30, DRAGONITE), 55); /* above 30: can't go down */

    /* in range: unchanged */
    r = hu_la_adjust(&l30, PIKACHU, 30, moves);
    CHECK_EQ(r.status, HU_LA_UNCHANGED);
    CHECK_EQ(r.level, 30);
    r = hu_la_adjust(&l50, PIKACHU, 53, moves);
    CHECK_EQ(r.status, HU_LA_UNCHANGED);
    /* up to the cup's minimum */
    r = hu_la_adjust(&l50, PIKACHU, 12, moves);
    CHECK_EQ(r.status, HU_LA_UP);
    CHECK_EQ(r.level, 50);
    /* down */
    moves[0] = THUNDERSHOCK; moves[1] = SLAM; moves[2] = THUNDER; moves[3] = SURF;
    r = hu_la_adjust(&l30, PIKACHU, 45, moves);
    CHECK_EQ(r.status, HU_LA_DOWN);
    CHECK_EQ(r.level, 30);
    CHECK_EQ(r.blocking_count, 0);
    r = hu_la_adjust(&l50, PIKACHU, 70, moves);
    CHECK_EQ(r.status, HU_LA_DOWN);
    CHECK_EQ(r.level, 51);
    /* refused by moves, in the order known */
    moves[0] = AGILITY; moves[1] = QUICK_ATTACK; moves[2] = THUNDER; moves[3] = SLAM;
    r = hu_la_adjust(&l30, PIKACHU, 40, moves);
    CHECK_EQ(r.status, HU_LA_BLOCKED_MOVES);
    CHECK_EQ(r.level, 30);
    CHECK_EQ(r.blocking_count, 1);
    CHECK_EQ(r.blocking[0], AGILITY);
    CHECK_EQ(r.blocking_level[0], 33);
    moves[0] = HARDEN; moves[1] = TACKLE; moves[2] = BODY_SLAM; moves[3] = 0;
    r = hu_la_adjust(&l30, SNORLAX, 60, moves);
    CHECK_EQ(r.status, HU_LA_BLOCKED_MOVES);
    CHECK_EQ(r.blocking_count, 1);
    CHECK_EQ(r.blocking[0], HARDEN);
    r = hu_la_adjust(&l50, SNORLAX, 60, moves); /* to 51: Harden (41) is fine */
    CHECK_EQ(r.status, HU_LA_DOWN);
    CHECK_EQ(r.level, 51);
    moves[0] = FIRE_SPIN; moves[1] = SLASH; moves[2] = WING_ATTACK; moves[3] = FLAMETHROWER;
    r = hu_la_adjust(&l30, CHARIZARD, 50, moves); /* minimum 36 > 30 */
    CHECK_EQ(r.status, HU_LA_BLOCKED_MIN);
    CHECK_EQ(r.level, 36);
    r = hu_la_adjust(&l50, CHARIZARD, 60, moves); /* to 51: Wing Attack is learnt at 36 */
    CHECK_EQ(r.status, HU_LA_DOWN);
    CHECK_EQ(r.level, 51);
    /* Dragonite: down to 55 only, and Wing Attack is learnt there */
    moves[0] = WING_ATTACK; moves[1] = SLAM; moves[2] = 0; moves[3] = 0;
    r = hu_la_adjust(&l50w, DRAGONITE, 80, moves);
    CHECK_EQ(r.status, HU_LA_DOWN);
    CHECK_EQ(r.level, 55);
    /* no moves given */
    r = hu_la_adjust(&l30, PIKACHU, 40, NULL);
    CHECK_EQ(r.status, HU_LA_DOWN);

    TEST_DONE();
}
