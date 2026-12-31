/* Level adjustment (docs/specs/LEVEL_ADJUSTMENT.md): a Pokémon outside a cup's level range is levelled up to the
 * cup's minimum or down to a legal level when it is picked. The save data is never changed (the port adjusts its
 * copy of the Pokémon and recalculates the stats with the same DVs and Stat Exp: hu_gb_stat / hu_gb_hp in stats.h,
 * or the game's own formula).
 *
 * Levelling down stops at the species' minimum obtainable level (the spec's table, Gen I and Gen II with
 * tradebacks), and is refused while the Pokémon knows a move it can only have learnt by level-up above the new
 * level. A move learnt by level-up in Red/Blue, Yellow, Gold/Silver or Crystal counts at the lowest level any of them
 * (or a pre-evolution) teaches it. A move the species can also get at any level (a Gen I or Gen II TM/HM, a Crystal
 * move tutor, a Gen II egg move of its family) never refuses a level, nor does one it never learns by level-up
 * (an event move, such as Pikachu's Surf). Move and species numbers are the games' own (#001-#251; move ids 1-251).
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

/* Whether `species` at `level` can know `move` in Gen I or Gen II with tradebacks: a TM/HM, tutor or egg move at any
 * level, a level-up move from the lowest level it is learnt at. For a game's own legality check (the pink names),
 * which knows only its own generation's sources: a move is legal if either accepts it. A move this refuses at a lower
 * level is one hu_la_adjust refuses to level down for. False for event moves and unknown species or moves. */
bool hu_la_move_legal(int species, int level, int move);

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
