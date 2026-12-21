#include "hippodrome/rental_nav.h"
#include "test.h"

#include <string.h>

static hu_rn_grid G(int cursor, int first_row) {
    hu_rn_grid g = { cursor, first_row };
    return g;
}

int main(void) {
    hu_rn_grid g;

    /* Stadium Zero's L50-55 grid: 40 rentals, 4 columns, 3 rows shown (10 rows) */
    g = hu_rn_page(G(1, 0), 40, 4, 3, 1); /* row 0 -> row 3, view rows 3-5 */
    CHECK_EQ(g.cursor, 13);
    CHECK_EQ(g.first_row, 3);
    g = hu_rn_page(G(6, 0), 40, 4, 3, 1); /* row 1 (2nd on screen) -> row 4, still 2nd on screen */
    CHECK_EQ(g.cursor, 18);
    CHECK_EQ(g.first_row, 3);
    g = hu_rn_page(G(26, 5), 40, 4, 3, 1); /* row 6 -> row 9 (last); the view stops at the last page (7-9) */
    CHECK_EQ(g.cursor, 38);
    CHECK_EQ(g.first_row, 7);
    g = hu_rn_page(G(38, 7), 40, 4, 3, 1); /* already on the last row: stays */
    CHECK_EQ(g.cursor, 38);
    CHECK_EQ(g.first_row, 7);
    g = hu_rn_page(G(38, 7), 40, 4, 3, -1); /* up: row 6, view 4-6 */
    CHECK_EQ(g.cursor, 26);
    CHECK_EQ(g.first_row, 4);
    g = hu_rn_page(G(9, 1), 40, 4, 3, -1); /* row 2 -> row 0, view from 0 */
    CHECK_EQ(g.cursor, 1);
    CHECK_EQ(g.first_row, 0);
    g = hu_rn_page(G(2, 0), 40, 4, 3, -1); /* already on the first row */
    CHECK_EQ(g.cursor, 2);
    CHECK_EQ(g.first_row, 0);
    /* L1-30: 33 rentals, the last row holds one */
    g = hu_rn_page(G(27, 5), 33, 4, 3, 1); /* row 6, column 3 -> row 8 has only cell 32 */
    CHECK_EQ(g.cursor, 32);
    CHECK_EQ(g.first_row, 6);
    /* a cursor standing on an empty cell of that row still pages up, and stays where it is on the way down */
    g = hu_rn_page(G(35, 6), 33, 4, 3, -1); /* row 8, column 3 -> row 5 */
    CHECK_EQ(g.cursor, 23);
    CHECK_EQ(g.first_row, 3);
    g = hu_rn_page(G(35, 6), 33, 4, 3, 1);
    CHECK_EQ(g.cursor, 35);
    CHECK_EQ(g.first_row, 6);
    g = hu_rn_page(G(36, 6), 33, 4, 3, -1); /* past the last row: not in the grid */
    CHECK_EQ(g.cursor, 36);
    /* a grid that fits on one page */
    g = hu_rn_page(G(5, 0), 9, 4, 3, 1);
    CHECK_EQ(g.cursor, 8);
    CHECK_EQ(g.first_row, 0);
    /* bad input is returned as it is */
    g = hu_rn_page(G(50, 0), 40, 4, 3, 1);
    CHECK_EQ(g.cursor, 50);

    /* hover: three filled, the hover reaches slot 3 (the first empty one) */
    CHECK_EQ(hu_rn_hover_step(0, 1, 3, 6, false), 1);
    CHECK_EQ(hu_rn_hover_step(2, 1, 3, 6, false), 3);
    CHECK_EQ(hu_rn_hover_step(3, 1, 3, 6, false), 3);
    CHECK_EQ(hu_rn_hover_step(3, 1, 3, 6, true), 0);
    CHECK_EQ(hu_rn_hover_step(0, -1, 3, 6, false), 0);
    CHECK_EQ(hu_rn_hover_step(0, -1, 3, 6, true), 3);
    CHECK_EQ(hu_rn_hover_step(5, 1, 6, 6, false), 5); /* full party: slots 0-5 */
    CHECK_EQ(hu_rn_hover_step(5, 1, 6, 6, true), 0);
    CHECK_EQ(hu_rn_hover_step(0, 1, 0, 6, false), 0); /* empty party: only slot 0 */
    CHECK_EQ(hu_rn_hover_step(5, -1, 2, 6, false), 1); /* a hover past the reach is pulled back first */

    /* remove */
    {
        int a[6] = { 10, 11, 12, 13, 14, 15 };
        CHECK(hu_rn_remove_slot(a, 6, sizeof a[0], 1));
        CHECK_EQ(a[0], 10);
        CHECK_EQ(a[1], 12);
        CHECK_EQ(a[4], 15);
        CHECK_EQ(a[5], 15);
        CHECK(hu_rn_remove_slot(a, 6, sizeof a[0], 5));
        CHECK(!hu_rn_remove_slot(a, 6, sizeof a[0], 6));
        CHECK(!hu_rn_remove_slot(a, 6, sizeof a[0], -1));
    }

    /* names */
    CHECK(hu_rn_name_compare("abra", "Alakazam") < 0);
    CHECK(hu_rn_name_compare("Évoli", "Ectoplasma") > 0); /* é is e: "ev" after "ec" */
    CHECK(hu_rn_name_compare("Évoli", "Feurigel") < 0);
    CHECK(hu_rn_name_compare("Ditto", "ditto") != 0);   /* ties fall back to the bytes */
    CHECK(hu_rn_name_compare("Straße", "Strasse") != 0);
    CHECK(hu_rn_name_compare("Straße", "Strassf") < 0); /* ß as ss */
    CHECK(hu_rn_name_compare("Nidoran♀", "Nidoran♂") != 0);
    CHECK(hu_rn_name_compare("Nidoran♂", "Nidorina") < 0);
    CHECK(hu_rn_name_compare("Mr. Mime", "Mew") > 0);
    CHECK(hu_rn_name_compare("Pokémon", "pokemon") != 0);
    CHECK(hu_rn_name_compare("Pokémon", "pokemoo") < 0);
    CHECK(hu_rn_name_compare("Œil", "oeuf") < 0);
    CHECK(hu_rn_name_compare("Zubat", "Łabędź") > 0);
    /* kana: gojūon order, voiced right after their plain kana */
    CHECK(hu_rn_name_compare("アーボ", "イーブイ") < 0);
    CHECK(hu_rn_name_compare("カイリュー", "ガルーラ") < 0);
    CHECK(hu_rn_name_compare("ガルーラ", "キャタピー") < 0);
    CHECK(hu_rn_name_compare("フシギバナ", "ピカチュウ") > 0); /* フ (U+30D5) after ピ (U+30D4) */
    /* katakana and hiragana alike: Zero's スりーパー (hiragana り) between スターミー and スピアー */
    CHECK(hu_rn_name_compare("スりーパー", "スターミー") > 0);
    CHECK(hu_rn_name_compare("スりーパー", "スピアー") > 0);
    CHECK(hu_rn_name_compare("スりーパー", "ストライク") > 0);
    CHECK(hu_rn_name_compare("スりーパー", "スリーパー") != 0); /* (a tie on the folded kana falls back to the bytes) */
    CHECK(hu_rn_name_compare("カイりキー", "カイロス") < 0);
    /* hangul: dictionary order */
    CHECK(hu_rn_name_compare("가디", "나옹") < 0);
    CHECK(hu_rn_name_compare("피카츄", "파이리") > 0);
    CHECK(hu_rn_name_compare("", "a") < 0);
    CHECK(hu_rn_name_compare(NULL, NULL) == 0);
    /* broken UTF-8 does not run off the end */
    CHECK(hu_rn_name_compare("\xE3\x82", "\xE3") != 0);

    {
        const char* names[] = { "Venusaur", "Abra", "Évoli", "abra", NULL, "Eevee" };
        int order[6];
        hu_rn_sort_order(names, 6, order);
        CHECK_EQ(order[0], 1); /* Abra, abra: equal folded, then by bytes */
        CHECK_EQ(order[1], 3);
        CHECK_EQ(order[2], 5); /* Eevee */
        CHECK_EQ(order[3], 2); /* Évoli */
        CHECK_EQ(order[4], 0);
        CHECK_EQ(order[5], 4); /* NULL last */
    }
    {
        const char* names[] = { "b", "a", "a", "a" };
        int order[4];
        hu_rn_sort_order(names, 4, order);
        CHECK_EQ(order[0], 1); /* stable */
        CHECK_EQ(order[1], 2);
        CHECK_EQ(order[2], 3);
        CHECK_EQ(order[3], 0);
    }
    TEST_DONE();
}
