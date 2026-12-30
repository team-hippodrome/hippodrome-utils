/* Tables of src/level_adjustment_data.c (written by tools/level_adjustment/gen_learnsets.py). Internal. */
#ifndef HIPPODROME_LEVEL_ADJUSTMENT_DATA_H
#define HIPPODROME_LEVEL_ADJUSTMENT_DATA_H

#define HU_LA_NUM_SPECIES 251
#define HU_LA_NUM_MOVES 251
#define HU_LA_MOVE_BYTES ((HU_LA_NUM_MOVES + 8) / 8)

typedef struct hu_la_learn {
    unsigned char move;
    unsigned char level;
} hu_la_learn;

extern const unsigned char hu_la_any_level[HU_LA_NUM_SPECIES][HU_LA_MOVE_BYTES];
extern const hu_la_learn hu_la_learns[];
extern const unsigned short hu_la_learn_offsets[HU_LA_NUM_SPECIES + 1];
extern const unsigned char hu_la_min_levels[HU_LA_NUM_SPECIES][2];

#endif
