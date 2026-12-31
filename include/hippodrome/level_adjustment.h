/* Level adjustment (docs/specs/LEVEL_ADJUSTMENT.md): a Pokémon outside a cup's level range is levelled up to the
 * cup's minimum or down to a legal level when it is picked. The save data is never changed (the port adjusts its
 * copy of the Pokémon and recalculates the stats with the same DVs and Stat Exp: hu_gb_stat / hu_gb_hp in stats.h,
 * or the game's own formula).
 *
 * Levelling down stops at the species' minimum obtainable level (the spec's table, Gen I and Gen II with
 * tradebacks), and is refused while its moveset would be illegal at the new level. Legal here means obtainable in
 * Red/Blue, Yellow, Gold/Silver or Crystal with Time Capsule trade-backs (hu_la_move_legal_level): a level-up move
 * from the lowest level any of them (or a pre-evolution) teaches it; Lv. 5 for one a Gen II egg hatches with because
 * both parents know it; any level for a Gen I or Gen II TM/HM, a Crystal move tutor move or a Gen II egg move of its
 * family. A move the species never gets in those games (an event move, such as Pikachu's Surf) never refuses a level:
 * the game's own check decides those. Move and species numbers are the games' own (#001-#251; move ids 1-251).
 *
 * Nothing here knows a game's memory layout or its cups: the port fills hu_la_rules for the cup being entered. */
#ifndef HIPPODROME_LEVEL_ADJUSTMENT_H
#define HIPPODROME_LEVEL_ADJUSTMENT_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HU_LA_MAX_MOVES 4

/* A cup's level rules. */
typedef struct hu_la_rules {
    uint8_t min_level; /* lowest level allowed (1 when the cup has none) */
    uint8_t max_level; /* highest level allowed */
    uint16_t level_cap; /* the most the brought Pokémon's levels may add up to; 0 when the cup has no total */
    uint8_t brought;    /* Pokémon brought to each battle, for the total (Zero / Stadium: 3; Nintendo Cup: 3 of 6) */
    bool jp_blue;       /* count Japanese Blue's in-game trades (the game takes Japanese Gen I carts) */
} hu_la_rules;

typedef enum hu_la_status {
    HU_LA_UNCHANGED = 0,  /* already allowed: the level stays */
    HU_LA_UP,             /* levelled up to `level` */
    HU_LA_DOWN,           /* levelled down to `level` */
    HU_LA_BLOCKED_MIN,    /* can't go down: its minimum obtainable level (`level`) is above the cup's limit */
    HU_LA_BLOCKED_MOVES,  /* can't go down to `level`: it knows the moves in `blocking` */
} hu_la_status;

typedef struct hu_la_result {
    hu_la_status status;
    uint8_t level; /* the new level (UP / DOWN), the level it was refused (BLOCKED_MOVES) or the minimum (BLOCKED_MIN);
                      the Pokémon's own level when UNCHANGED */
    uint8_t blocking_count;
    uint8_t blocking[HU_LA_MAX_MOVES];        /* the moves that refuse it, in the order the Pokémon knows them */
    uint8_t blocking_level[HU_LA_MAX_MOVES];  /* the lowest level each one is learnt at */
} hu_la_result;

/* The lowest level the species can be obtained at (the spec's table), with jp_blue Japanese Blue's lower ones;
 * 0 for a number outside #001-#251. */
int hu_la_min_obtainable_level(int species, bool jp_blue);

/* The lowest level `species` can know `move` at: 0 when any level will do (TM/HM, tutor, egg move, never learnt by
 * level-up, or an unknown species or move), else the lowest level-up level. */
int hu_la_move_min_level(int species, int move);

/* Whether `species` can legally know `move`, trade-backs included: -1 when it never gets it in these games (or for
 * an unknown species or move), 0 at any level, else the lowest level it can know it at. For a port's own moveset
 * legality check: the move is legal at `level` when the result is 0 or at most `level`. */
int hu_la_move_legal_level(int species, int move);

/* The level a Pokémon above the cup's limit is levelled down to: the cup's highest level, or with a total the
 * largest level `brought` Pokémon can all have (155 / 3 = 51), never below the cup's minimum nor the species'
 * minimum obtainable level. Above max_level means it can't go down. */
int hu_la_level_down_target(const hu_la_rules* rules, int species);

/* What happens to a Pokémon of `species` at `level` with `moves` (0 = empty slot) when it is picked for the cup. */
hu_la_result hu_la_adjust(const hu_la_rules* rules, int species, int level, const uint8_t moves[HU_LA_MAX_MOVES]);

#ifdef __cplusplus
}
#endif

#endif
