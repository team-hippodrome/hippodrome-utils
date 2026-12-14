/* Announcer subtitles (docs/specs/SUBTITLES.md): the parts every port shares, the timing of a line (it stays up while
 * it plays and HU_SUBTITLE_HOLD_FRAMES after) and the wrapping of its text to the box (at spaces, between CJK
 * characters with the kinsoku rules, at a newline, and inside a word only when the word alone is too wide).
 *
 * The port keeps the rest: where a line starts and whether it still plays, its text, the box and the glyphs (which
 * give the widths the wrapping uses, through a callback).
 *
 * Moved from the three ports' own copies (Plethron game/src/subtitles.c, Stadion and Diaulos
 * src/port/enhancements/subtitles.c). */
#ifndef HIPPODROME_SUBTITLES_H
#define HIPPODROME_SUBTITLES_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Frames a line stays up after its sound ends, so very short clips stay readable. */
#define HU_SUBTITLE_HOLD_FRAMES 45

/* ---- timing ---- */

typedef struct hu_subtitle_timer {
    uint32_t seen_serial; /* the serial of the last line taken */
    uint32_t id;          /* the current line's id (the port's own: a sound id, an effect id, ...) */
    int16_t hold;         /* frames left once the sound has ended */
    bool active;          /* a line is up (playing, or within its hold time) */
    bool changed;         /* the last tick took a new line (the port copies whatever else it published with it) */
} hu_subtitle_timer;

/* `serial` is the port's line counter as it stands now: the first line published after this is the first shown. */
void hu_subtitle_timer_init(hu_subtitle_timer* t, uint32_t serial);
/* Once per drawn frame, whatever the Subtitles setting (turning them off mid-line does not desync the timing).
 * `serial` / `id`: the line the port published last (a new serial makes it current, even when the id repeats);
 * `playing`: whether the current line's sound still plays (the port asks its sound driver; ignored on the frame a new
 * line is taken). Returns whether a line is up. */
bool hu_subtitle_timer_tick(hu_subtitle_timer* t, uint32_t serial, uint32_t id, bool playing);
/* Keeps line `id` up (a test aid: PORT_SUBTITLE_TEST in every port). */
void hu_subtitle_timer_pin(hu_subtitle_timer* t, uint32_t id);

/* ---- wrapping ---- */

/* CJK characters break anywhere (Japanese and Chinese have no spaces); Latin and Hangul break at spaces only. */
bool hu_subtitle_is_cjk(uint32_t cp);
/* Kinsoku: no line starts with closing punctuation, the long vowel mark or a small kana (nor with ! ? . ,). */
bool hu_subtitle_no_break_before(uint32_t cp);

/* A wrapped line: [start, end) in the units of the text given (characters for hu_subtitle_wrap, bytes for
 * hu_subtitle_wrap_utf8), leading and trailing spaces left out. */
typedef struct hu_subtitle_line {
    int start;
    int end;
} hu_subtitle_line;

/* The pen advance of character `index` (code point `cp`) in the port's glyphs, in the same units as `max_width`. */
typedef int (*hu_subtitle_advance_fn)(int index, uint32_t cp, void* user);

/* Wraps `count` characters (`cps`: their code points; '\n', or a literal backslash + 'n', forces a break) into lines no
 * wider than `max_width`. Returns the number of lines, at most `max_lines` (the rest of the text is dropped). The
 * index given to `advance` lets a port whose text is not code points (a game font's codes) look its own glyph up. */
int hu_subtitle_wrap(const uint32_t* cps, int count, int max_width, hu_subtitle_advance_fn advance, void* user,
                     hu_subtitle_line* lines, int max_lines);

/* The same for UTF-8 text (decoded with hu_utf8_next): the lines are byte offsets into `text`, and `advance` gets the
 * byte offset of each character as its index. At most HU_SUBTITLE_MAX_CHARS characters are wrapped. */
#define HU_SUBTITLE_MAX_CHARS 512
int hu_subtitle_wrap_utf8(const char* text, int max_width, hu_subtitle_advance_fn advance, void* user,
                          hu_subtitle_line* lines, int max_lines);

#ifdef __cplusplus
}
#endif

#endif
