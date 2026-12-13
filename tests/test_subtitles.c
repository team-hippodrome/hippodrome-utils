#include "hippodrome/subtitles.h"
#include "test.h"

#include <string.h>

/* every character 1 wide, CJK 2 */
static int adv(int index, uint32_t cp, void* user) {
    (void)index;
    (void)user;
    return hu_subtitle_is_cjk(cp) ? 2 : 1;
}

static int wrap(const char* text, int width, hu_subtitle_line* lines) {
    return hu_subtitle_wrap_utf8(text, width, adv, NULL, lines, 6);
}

static int line_is(const char* text, const hu_subtitle_line* l, const char* want) {
    return (size_t)(l->end - l->start) == strlen(want) && memcmp(text + l->start, want, strlen(want)) == 0;
}

int main(void) {
    hu_subtitle_timer t;
    hu_subtitle_line l[6];
    int n;

    /* timing: up while playing, then 45 frames, then gone; a new serial restarts it */
    hu_subtitle_timer_init(&t, 0);
    CHECK(!hu_subtitle_timer_tick(&t, 0, 7, false));
    CHECK(hu_subtitle_timer_tick(&t, 1, 0x3012, false));
    CHECK(t.changed);
    CHECK_EQ(t.id, 0x3012);
    for (int i = 0; i < 100; i++) CHECK(hu_subtitle_timer_tick(&t, 1, 0x3012, true));
    CHECK(!t.changed);
    for (int i = 0; i < HU_SUBTITLE_HOLD_FRAMES - 1; i++) CHECK(hu_subtitle_timer_tick(&t, 1, 0x3012, false));
    CHECK(!hu_subtitle_timer_tick(&t, 1, 0x3012, false));
    CHECK(hu_subtitle_timer_tick(&t, 2, 0x3012, false)); /* the same line again */
    CHECK(t.changed);
    hu_subtitle_timer_pin(&t, 5);
    for (int i = 0; i < 200; i++) {
        hu_subtitle_timer_pin(&t, 5);
        CHECK(hu_subtitle_timer_tick(&t, 2, 0, false));
    }
    CHECK_EQ(t.id, 5);

    /* Latin: at spaces, spaces dropped at both ends of a line */
    const char* a = "  What a hit!  It's super effective";
    n = wrap(a, 10, l);
    CHECK_EQ(n, 4);
    CHECK(line_is(a, &l[0], "What a"));
    CHECK(line_is(a, &l[1], "hit!  It's"));
    CHECK(line_is(a, &l[2], "super"));
    CHECK(line_is(a, &l[3], "effective"));

    /* a word wider than the line breaks where it overflows */
    const char* b = "Supercalifragilistic";
    n = wrap(b, 8, l);
    CHECK_EQ(n, 3);
    CHECK(line_is(b, &l[0], "Supercal"));
    CHECK(line_is(b, &l[1], "ifragili"));
    CHECK(line_is(b, &l[2], "stic"));

    /* forced breaks: a newline and a literal backslash-n */
    const char* c = "One\nTwo\\nThree";
    n = wrap(c, 40, l);
    CHECK_EQ(n, 3);
    CHECK(line_is(c, &l[0], "One"));
    CHECK(line_is(c, &l[1], "Two"));
    CHECK(line_is(c, &l[2], "Three"));

    /* Japanese: anywhere between characters, never in front of 。 or a small kana */
    const char* d = "きゅうしょにあたった。"; /* 11 characters, 2 wide each */
    n = wrap(d, 8, l);
    CHECK_EQ(n, 3);
    CHECK(line_is(d, &l[0], "きゅう")); /* ょ cannot start a line: し goes down with it */
    CHECK(line_is(d, &l[1], "しょにあ"));
    CHECK(line_is(d, &l[2], "たった。"));
    n = wrap(d, 20, l); /* 。 cannot start a line: た goes down with it */
    CHECK_EQ(n, 2);
    CHECK(line_is(d, &l[0], "きゅうしょにあたっ"));
    CHECK(line_is(d, &l[1], "た。"));

    /* Hangul breaks at spaces only */
    const char* e = "급소에 맞았다";
    n = wrap(e, 6, l);
    CHECK_EQ(n, 2);
    CHECK(line_is(e, &l[0], "급소에"));
    CHECK(line_is(e, &l[1], "맞았다"));

    /* line limit */
    n = hu_subtitle_wrap_utf8("a b c d e f g h", 1, adv, NULL, l, 3);
    CHECK_EQ(n, 3);

    /* the code point form gives indices */
    const uint32_t cps[] = { 'a', ' ', 'b' };
    n = hu_subtitle_wrap(cps, 3, 1, adv, NULL, l, 6);
    CHECK_EQ(n, 2);
    CHECK_EQ(l[1].start, 2);
    CHECK_EQ(l[1].end, 3);
    TEST_DONE();
}
