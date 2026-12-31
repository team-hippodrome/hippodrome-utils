/* Level adjustment (docs/specs/LEVEL_ADJUSTMENT.md, include/hippodrome/level_adjustment.h). */
#include "hippodrome/level_adjustment.h"

#include <stddef.h>
#include <string.h>

#include "level_adjustment_data.h"

int hu_la_min_obtainable_level(int species, bool jp_blue) {
    if (species < 1 || species > HU_LA_NUM_SPECIES) {
        return 0;
    }
    return jp_blue ? hu_la_species[species - 1].min_level_jp_blue : hu_la_species[species - 1].min_level;
}

int hu_la_move_min_level(int species, int move) {
    int level = hu_la_move_legal_level(species, move);
    return level < 0 ? 0 : level;
}

int hu_la_move_legal_level(int species, int move) {
    const hu_la_species_data* d;
    const unsigned char* a;
    const hu_la_learn* l;
    if (species < 1 || species > HU_LA_NUM_SPECIES || move < 1 || move > HU_LA_NUM_MOVES) {
        return -1;
    }
    d = &hu_la_species[species - 1];
    for (a = d->any; *a != HU_MOVE_NONE; a++) {
        if (*a == move) {
            return 0;
        }
    }
    for (l = d->learns; l->move != HU_MOVE_NONE; l++) {
        if (l->move == move) {
            return l->level;
        }
    }
    return -1;
}

int hu_la_level_down_target(const hu_la_rules* rules, int species) {
    int target = rules->max_level;
    int min_obtainable = hu_la_min_obtainable_level(species, rules->jp_blue);
    if (rules->level_cap != 0 && rules->brought > 0) {
        int share = rules->level_cap / rules->brought;
        if (share < target) {
            target = share;
        }
    }
    if (target < rules->min_level) {
        target = rules->min_level;
    }
    if (target < min_obtainable) {
        target = min_obtainable;
    }
    return target;
}

hu_la_result hu_la_adjust(const hu_la_rules* rules, int species, int level, const uint8_t moves[HU_LA_MAX_MOVES]) {
    hu_la_result r;
    int i;

    memset(&r, 0, sizeof r);
    r.status = HU_LA_UNCHANGED;
    r.level = (uint8_t)level;
    if (level < rules->min_level) {
        r.status = HU_LA_UP;
        r.level = rules->min_level;
        return r;
    }
    if (level <= rules->max_level) {
        return r;
    }
    r.level = (uint8_t)hu_la_level_down_target(rules, species);
    if (r.level > rules->max_level) {
        r.status = HU_LA_BLOCKED_MIN;
        return r;
    }
    for (i = 0; i < HU_LA_MAX_MOVES; i++) {
        int need = moves != NULL ? hu_la_move_min_level(species, moves[i]) : 0;
        if (need > r.level) {
            r.blocking[r.blocking_count] = moves[i];
            r.blocking_level[r.blocking_count] = (uint8_t)need;
            r.blocking_count++;
        }
    }
    r.status = r.blocking_count > 0 ? HU_LA_BLOCKED_MOVES : HU_LA_DOWN;
    return r;
}
