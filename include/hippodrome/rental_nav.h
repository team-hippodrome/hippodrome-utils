/* Better rental navigation (docs/specs/BETTER_RENTAL_NAVIGATION.md): the game-independent parts of the rental
 * selection screen's extra buttons. The port reads its own screen (the rental grid, the party being built) and
 * applies the results; nothing here knows a game's layout.
 *
 *  - hu_rn_page: C-Up / C-Down move the rental grid's cursor by one page (the rows the grid shows), not one row.
 *  - hu_rn_hover_step: Z / LZ move the hovered party slot (where the next rental goes) right / left.
 *  - hu_rn_remove_slot: B takes the hovered Pokémon out of the party; the ones after it move left.
 *  - hu_rn_name_compare / hu_rn_sort_order: C-Right's alphabetical order, by the names as the player reads them
 *    (UTF-8, any of the ports' languages). */
#ifndef HIPPODROME_RENTAL_NAV_H
#define HIPPODROME_RENTAL_NAV_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A grid of `count` cells, `columns` wide, showing `visible_rows` rows from row `first_row`. */
typedef struct hu_rn_grid {
    int cursor;
    int first_row;
} hu_rn_grid;

/* One page up (`dir` < 0) or down (`dir` > 0) from `g`: the cursor moves by `visible_rows` rows in its column and the
 * view scrolls by the same rows, so the cursor keeps its place on the screen. At the ends the view stops at the first or
 * last page and the cursor at the first or last row; on a short last row the cursor goes to that row's last cell.
 * The cursor may start on an empty cell of a short last row, for games that let it stand there.
 * Returns the new position (the same one when it cannot move). */
hu_rn_grid hu_rn_page(hu_rn_grid g, int count, int columns, int visible_rows, int dir);

/* The hovered party slot after one step right (`dir` > 0) or left (`dir` < 0). The hover reaches the filled slots and
 * the first empty one after them (`filled` = how many slots are filled from the first, `capacity` = the party's size).
 * With `wrap` a step off one end comes back at the other (Stadium 2's overflow); without it the hover stops there. */
int hu_rn_hover_step(int hover, int dir, int filled, int capacity, bool wrap);

/* Takes slot `index` out of an array of `count` slots of `size` bytes each: the slots after it move one to the left.
 * The last slot keeps a copy of what was there; the caller marks it empty. Returns 0 when `index` is out of range. */
bool hu_rn_remove_slot(void* slots, int count, size_t size, int index);

/* Compares two UTF-8 names for alphabetical order: Latin letters without their accents (é as e, ß as ss, Œ as oe),
 * case ignored, digits as digits, katakana as hiragana (Stadium Zero draws リ with the hiragana り), then everything
 * else (kana, hangul, ...) by code point, which is the gojūon order for kana and the dictionary order for hangul. Ties (e.g. "Nidoran♀" / "Nidoran♂") fall back to the bytes. Like strcmp. */
int hu_rn_name_compare(const char* a, const char* b);

/* `order` (count entries) = the indices of `names` in alphabetical order (hu_rn_name_compare); equal names keep their
 * order. A NULL name sorts last. */
void hu_rn_sort_order(const char* const* names, int count, int* order);

#ifdef __cplusplus
}
#endif

#endif
