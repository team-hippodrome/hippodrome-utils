/* Tables of src/level_adjustment_data.c (written by tools/level_adjustment/gen_learnsets.py). Internal. */
#ifndef HIPPODROME_LEVEL_ADJUSTMENT_DATA_H
#define HIPPODROME_LEVEL_ADJUSTMENT_DATA_H

#include "hippodrome/pokemon_ids.h"

#define HU_LA_NUM_SPECIES HU_SPECIES_COUNT
#define HU_LA_NUM_MOVES HU_MOVE_COUNT

typedef struct hu_la_learn {
    unsigned char move;  /* hu_move */
    unsigned char level; /* the lowest level the species can legally know it at */
} hu_la_learn;

typedef struct hu_la_species_data {
    unsigned char min_level;         /* minimum obtainable level */
    unsigned char min_level_jp_blue; /* the same with Japanese Blue's in-game trades */
    const hu_la_learn* learns;       /* ends with HU_MOVE_NONE */
    const unsigned char* any;        /* moves known at any level; ends with HU_MOVE_NONE */
} hu_la_species_data;

extern const hu_la_species_data hu_la_species[HU_LA_NUM_SPECIES];

#endif
