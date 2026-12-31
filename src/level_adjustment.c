/* Level adjustment (docs/specs/LEVEL_ADJUSTMENT.md, include/hippodrome/level_adjustment.h). */
#include "hippodrome/level_adjustment.h"

#include <string.h>

#include "level_adjustment_data.h"

int hu_la_min_obtainable_level(int species, bool jp_blue) {
    if (species < 1 || species > HU_LA_NUM_SPECIES) {
        return 0;
    }
    return hu_la_min_levels[species - 1][jp_blue ? 1 : 0];
}

/* The move can be known at any level (TM/HM, tutor, egg move). */
static bool any_level(int species, int move) {
    return (hu_la_any_level[species - 1][move >> 3] & (1 << (move & 7))) != 0;
}

/* The lowest level-up level, 0 when the species doesn't learn the move by level-up. */
static int learnt_at(int species, int move) {
    int lo = hu_la_learn_offsets[species - 1];
    int hi = hu_la_learn_offsets[species];
    while (lo < hi) { /* sorted by move */
        int mid = (lo + hi) / 2;
        if (hu_la_learns[mid].move == move) {
            return hu_la_learns[mid].level;
        }
        if (hu_la_learns[mid].move < move) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return 0;
}

static bool in_range(int species, int move) {
    return species >= 1 && species <= HU_LA_NUM_SPECIES && move >= 1 && move <= HU_LA_NUM_MOVES;
}

int hu_la_move_min_level(int species, int move) {
    if (!in_range(species, move) || any_level(species, move)) {
        return 0;
    }
    return learnt_at(species, move);
}

bool hu_la_move_legal(int species, int level, int move) {
    int at;
    if (!in_range(species, move)) {
        return false;
    }
    if (any_level(species, move)) {
        return true;
    }
    at = learnt_at(species, move);
    return at != 0 && at <= level;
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
