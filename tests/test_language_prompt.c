#include "hippodrome/language_prompt.h"
#include "test.h"

#include <string.h>

int main(void) {
    CHECK(strcmp(hu_language_from_locale("ja_JP.UTF-8"), "jp") == 0);
    CHECK(strcmp(hu_language_from_locale("pt-BR"), "pt") == 0);
    CHECK(strcmp(hu_language_from_locale("ES"), "es") == 0);
    CHECK(strcmp(hu_language_from_locale("jp"), "jp") == 0);
    CHECK(strcmp(hu_language_from_locale("nl_NL"), "") == 0);
    CHECK(strcmp(hu_language_from_locale("english"), "") == 0);
    CHECK(strcmp(hu_language_from_locale(NULL), "") == 0);

    CHECK(hu_language_is_official("jp") && hu_language_is_official("de") && hu_language_is_official("en"));
    CHECK(!hu_language_is_official("pt") && !hu_language_is_official("ko") && !hu_language_is_official("nl"));

    CHECK_EQ(hu_language_prompt_kind_for("es", "en", true), HU_LANGUAGE_PROMPT_OFFICIAL);
    CHECK_EQ(hu_language_prompt_kind_for("jp", "en", false), HU_LANGUAGE_PROMPT_OFFICIAL_UNSUPPORTED);
    CHECK_EQ(hu_language_prompt_kind_for("ko", "en", true), HU_LANGUAGE_PROMPT_UNOFFICIAL);
    CHECK_EQ(hu_language_prompt_kind_for("es", "es", true), HU_LANGUAGE_PROMPT_NONE);
    CHECK_EQ(hu_language_prompt_kind_for("", "en", true), HU_LANGUAGE_PROMPT_NONE);
    CHECK_EQ(hu_language_prompt_kind_for("en", "fr", true), HU_LANGUAGE_PROMPT_OFFICIAL);
    CHECK(strcmp(hu_language_prompt_text_id(HU_LANGUAGE_PROMPT_UNOFFICIAL), "LANGUAGE_PROMPT_UNOFFICIAL") == 0);
    CHECK(hu_language_prompt_text_id(HU_LANGUAGE_PROMPT_NONE) == NULL);

    char buf[128];
    size_t n = hu_language_prompt_format("You have loaded {a_rom} ROM ({rom}), set to {locale}.", "English",
                                         "Spanish", buf, sizeof buf);
    CHECK(strcmp(buf, "You have loaded an English ROM (English), set to Spanish.") == 0);
    CHECK_EQ(n, strlen(buf));
    hu_language_prompt_format("{a_rom}", "Japanese", NULL, buf, sizeof buf);
    CHECK(strcmp(buf, "a Japanese") == 0);
    hu_language_prompt_format("{locale} {rom}", NULL, NULL, buf, sizeof buf);
    CHECK(strcmp(buf, "{locale} {rom}") == 0);
    n = hu_language_prompt_format("{rom}!", "Deutsch", NULL, buf, 4);
    CHECK_EQ(n, 8);
    CHECK(strcmp(buf, "Deu") == 0);
    TEST_DONE();
}
