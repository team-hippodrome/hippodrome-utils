#include "hippodrome/rental_nav.h"

#include <stdlib.h>
#include <string.h>

hu_rn_grid hu_rn_page(hu_rn_grid g, int count, int columns, int visible_rows, int dir) {
    hu_rn_grid out = g;
    int total_rows, max_first, row, col, first;

    if (count <= 0 || columns <= 0 || visible_rows <= 0 || dir == 0 || g.cursor < 0) {
        return g;
    }
    total_rows = (count + columns - 1) / columns;
    if (g.cursor >= total_rows * columns) return g; /* (an empty cell of a short last row is still in the grid) */
    max_first = (total_rows > visible_rows) ? total_rows - visible_rows : 0;
    row = g.cursor / columns;
    col = g.cursor % columns;
    first = g.first_row;
    if (first < 0) first = 0;
    if (first > max_first) first = max_first;

    if (dir > 0) {
        first += visible_rows;
        if (first > max_first) first = max_first;
        row += visible_rows;
        if (row > total_rows - 1) row = total_rows - 1;
        if (row >= first + visible_rows) first = row - visible_rows + 1;
    } else {
        first -= visible_rows;
        if (first < 0) first = 0;
        row -= visible_rows;
        if (row < 0) row = 0;
        if (row < first) first = row;
    }
    if (row == g.cursor / columns && first == g.first_row) return g;
    out.cursor = row * columns + col;
    if (out.cursor >= count) out.cursor = count - 1; /* a short last row: its last cell */
    out.first_row = first;
    return out;
}

int hu_rn_hover_step(int hover, int dir, int filled, int capacity, bool wrap) {
    int last;

    if (capacity <= 0) return 0;
    if (filled < 0) filled = 0;
    last = (filled < capacity) ? filled : capacity - 1; /* the filled slots and the first empty one */
    if (hover < 0) hover = 0;
    if (hover > last) hover = last;
    if (dir > 0) {
        if (hover < last) return hover + 1;
        return wrap ? 0 : hover;
    }
    if (dir < 0) {
        if (hover > 0) return hover - 1;
        return wrap ? last : hover;
    }
    return hover;
}

bool hu_rn_remove_slot(void* slots, int count, size_t size, int index) {
    unsigned char* p = (unsigned char*)slots;

    if (slots == NULL || index < 0 || index >= count || size == 0) return false;
    if (index + 1 < count) {
        memmove(p + (size_t)index * size, p + (size_t)(index + 1) * size, (size_t)(count - index - 1) * size);
    }
    return true;
}

/* ---- alphabetical order ---- */

/* Decodes one UTF-8 code point at *s and advances it (a stray byte counts as itself). */
static unsigned next_cp(const unsigned char** s) {
    const unsigned char* p = *s;
    unsigned c = p[0];
    int n = 0, i;

    if (c < 0x80) {
        *s = p + 1;
        return c;
    }
    if ((c & 0xE0) == 0xC0) {
        n = 1;
        c &= 0x1F;
    } else if ((c & 0xF0) == 0xE0) {
        n = 2;
        c &= 0x0F;
    } else if ((c & 0xF8) == 0xF0) {
        n = 3;
        c &= 0x07;
    } else {
        *s = p + 1;
        return c;
    }
    for (i = 1; i <= n; i++) {
        if ((p[i] & 0xC0) != 0x80) {
            *s = p + 1;
            return p[0];
        }
        c = (c << 6) | (p[i] & 0x3F);
    }
    *s = p + n + 1;
    return c;
}

/* The base letters of U+00C0..U+017F, lowercase ('.' = keep the code point; Æ ß Œ Ĳ are two letters, in fold). */
static const char kLatin[0xC0 + 1] =
    /* C0 */ "aaaaaa.ceeeeiiii"
    /* D0 */ "dnooooo.ouuuuyt."
    /* E0 */ "aaaaaa.ceeeeiiii"
    /* F0 */ "dnooooo.ouuuuyty"
    /* 100 */ "aaaaaaccccccccdd"
    /* 110 */ "ddeeeeeeeeeegggg"
    /* 120 */ "gggghhhhiiiiiiii"
    /* 130 */ "iiiijjkkklllllll"
    /* 140 */ "lllnnnnnnnnnoooo"
    /* 150 */ "oo..rrrrrrssssss"
    /* 160 */ "ssttttttuuuuuuuu"
    /* 170 */ "uuuuwwyyyzzzzzzs";

/* Folds one code point to up to two units in out[]; returns how many. */
static int fold(unsigned c, unsigned out[2]) {
    if (c >= 0x30A1 && c <= 0x30F6) { /* katakana as hiragana (Stadium Zero writes リ as り in katakana names) */
        out[0] = c - 0x60;
        return 1;
    }
    if (c >= 'A' && c <= 'Z') {
        out[0] = c - 'A' + 'a';
        return 1;
    }
    if (c >= 0xC0 && c <= 0x17F) {
        char b = kLatin[c - 0xC0];
        if (c == 0xC6 || c == 0xE6) { /* Æ æ */
            out[0] = 'a';
            out[1] = 'e';
            return 2;
        }
        if (c == 0xDF) { /* ß */
            out[0] = 's';
            out[1] = 's';
            return 2;
        }
        if (c == 0x152 || c == 0x153) { /* Œ œ */
            out[0] = 'o';
            out[1] = 'e';
            return 2;
        }
        if (c == 0x132 || c == 0x133) { /* Ĳ ĳ */
            out[0] = 'i';
            out[1] = 'j';
            return 2;
        }
        if (b >= 'a' && b <= 'z') {
            out[0] = (unsigned)b;
            return 1;
        }
    }
    out[0] = c;
    return 1;
}

typedef struct {
    const unsigned char* s;
    unsigned buf[2];
    int n, i;
} folder;

static unsigned fold_next(folder* f) {
    if (f->i < f->n) return f->buf[f->i++];
    if (*f->s == '\0') return 0;
    f->n = fold(next_cp(&f->s), f->buf);
    f->i = 1;
    return f->buf[0];
}

int hu_rn_name_compare(const char* a, const char* b) {
    folder fa = { (const unsigned char*)(a ? a : ""), { 0, 0 }, 0, 0 };
    folder fb = { (const unsigned char*)(b ? b : ""), { 0, 0 }, 0, 0 };
    int r;

    for (;;) {
        unsigned x = fold_next(&fa), y = fold_next(&fb);
        if (x != y) return (x < y) ? -1 : 1;
        if (x == 0) break;
    }
    r = strcmp(a ? a : "", b ? b : "");
    return (r > 0) - (r < 0);
}

void hu_rn_sort_order(const char* const* names, int count, int* order) {
    int i, j;

    for (i = 0; i < count; i++) order[i] = i;
    /* insertion sort: stable, and the lists are a few dozen names */
    for (i = 1; i < count; i++) {
        int k = order[i];
        for (j = i; j > 0; j--) {
            const char* pa = names[order[j - 1]];
            const char* pb = names[k];
            int c;
            if (pa == NULL) {
                c = (pb == NULL) ? 0 : 1;
            } else if (pb == NULL) {
                c = -1;
            } else {
                c = hu_rn_name_compare(pa, pb);
            }
            if (c <= 0) break;
            order[j] = order[j - 1];
        }
        order[j] = k;
    }
}
