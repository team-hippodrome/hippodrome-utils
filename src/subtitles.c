/* Announcer subtitles: timing and wrapping (hippodrome/subtitles.h). */
#include "hippodrome/subtitles.h"
#include "hippodrome/text_font.h"

#include <stddef.h>

/* ---- timing ---- */

void hu_subtitle_timer_init(hu_subtitle_timer* t, uint32_t serial) {
    t->seen_serial = serial;
    t->id = 0;
    t->hold = 0;
    t->active = false;
    t->changed = false;
}

bool hu_subtitle_timer_tick(hu_subtitle_timer* t, uint32_t serial, uint32_t id, bool playing) {
    t->changed = false;
    if (serial != t->seen_serial) {
        t->seen_serial = serial;
        t->id = id;
        t->active = true;
        t->hold = HU_SUBTITLE_HOLD_FRAMES;
        t->changed = true;
    } else if (t->active && !playing) {
        if (--t->hold <= 0) {
            t->active = false;
        }
    }
    return t->active;
}

void hu_subtitle_timer_pin(hu_subtitle_timer* t, uint32_t id) {
    t->changed = !t->active || t->id != id;
    t->id = id;
    t->active = true;
    t->hold = HU_SUBTITLE_HOLD_FRAMES;
}

/* ---- wrapping ---- */

bool hu_subtitle_is_cjk(uint32_t cp) {
    return cp >= 0x2E80 && !(cp >= 0xAC00 && cp <= 0xD7A3);
}

bool hu_subtitle_no_break_before(uint32_t cp) {
    static const uint32_t kChars[] = {
        '!',    '?',    '.',    ',',
        0x3001, 0x3002, 0xFF01, 0xFF1F, 0xFF0C, 0xFF0E, 0x2026, /* 、。！？，．… */
        0x300D, 0x300F, 0xFF09,                                 /* 」』） */
        0x30FC,                                                 /* ー */
        0x3041, 0x3043, 0x3045, 0x3047, 0x3049, 0x3063, 0x3083, 0x3085, 0x3087, /* small hiragana */
        0x30A1, 0x30A3, 0x30A5, 0x30A7, 0x30A9, 0x30C3, 0x30E3, 0x30E5, 0x30E7, /* small katakana */
    };
    for (size_t i = 0; i < sizeof kChars / sizeof kChars[0]; i++) {
        if (kChars[i] == cp) {
            return true;
        }
    }
    return false;
}

int hu_subtitle_wrap(const uint32_t* cps, int count, int max_width, hu_subtitle_advance_fn advance, void* user,
                     hu_subtitle_line* lines, int max_lines) {
    int n = 0;
    int p = 0;

    while (p < count && n < max_lines) {
        int start, brk = -1, resume = -1, x = 0, i;
        uint32_t prev = 0;

        while (p < count && cps[p] == ' ') { /* a line's leading spaces */
            p++;
        }
        if (p >= count) {
            break;
        }
        start = p;
        for (i = start; i < count; i++) {
            const uint32_t cp = cps[i];
            int w;

            if (cp == '\\' && i + 1 < count && cps[i + 1] == 'n') { /* a literal \n in a table cell */
                brk = i;
                resume = i + 2;
                goto line_done;
            }
            if (cp == '\n') {
                brk = i;
                resume = i + 1;
                goto line_done;
            }
            if (cp == ' ') {
                brk = i;
                resume = i + 1;
            } else if (i != start && prev != ' ' && (hu_subtitle_is_cjk(cp) || hu_subtitle_is_cjk(prev)) &&
                       !hu_subtitle_no_break_before(cp)) {
                brk = i;
                resume = i;
            }
            w = advance != NULL ? advance(i, cp, user) : 1;
            if (x + w > max_width && i != start) {
                if (brk < 0 || brk == start) { /* one word alone is too wide: broken where it overflows */
                    brk = i;
                    resume = i;
                }
                goto line_done;
            }
            x += w;
            prev = cp;
        }
        brk = count;
        resume = count;
    line_done:
        while (brk > start && cps[brk - 1] == ' ') { /* and its trailing spaces */
            brk--;
        }
        lines[n].start = start;
        lines[n].end = brk;
        n++;
        p = resume;
    }
    return n;
}

typedef struct utf8_wrap {
    const int* offsets;
    hu_subtitle_advance_fn advance;
    void* user;
} utf8_wrap;

static int utf8_advance(int index, uint32_t cp, void* user) {
    const utf8_wrap* u = user;
    return u->advance != NULL ? u->advance(u->offsets[index], cp, u->user) : 1;
}

int hu_subtitle_wrap_utf8(const char* text, int max_width, hu_subtitle_advance_fn advance, void* user,
                          hu_subtitle_line* lines, int max_lines) {
    uint32_t cps[HU_SUBTITLE_MAX_CHARS];
    int offsets[HU_SUBTITLE_MAX_CHARS + 1];
    const char* p = text;
    int count = 0;
    int n;
    utf8_wrap u;

    if (text == NULL) {
        return 0;
    }
    while (*p != '\0' && count < HU_SUBTITLE_MAX_CHARS) {
        offsets[count] = (int)(p - text);
        cps[count] = hu_utf8_next(&p);
        count++;
    }
    offsets[count] = (int)(p - text);
    u.offsets = offsets;
    u.advance = advance;
    u.user = user;
    n = hu_subtitle_wrap(cps, count, max_width, utf8_advance, &u, lines, max_lines);
    for (int i = 0; i < n; i++) {
        lines[i].start = offsets[lines[i].start];
        lines[i].end = offsets[lines[i].end];
    }
    return n;
}
