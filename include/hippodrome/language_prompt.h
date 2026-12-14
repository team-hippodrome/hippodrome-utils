/* The first-boot language prompt (docs/specs/TRANSLATION.md, "Language Selection Procedure"): which prompt a player
 * gets for their system language and the game's, and the prompt strings' placeholders.
 *
 * The port keeps the rest: reading the system locale (SDL), the ROM's language, the strings (its port.csv), drawing
 * the prompt in its launcher and storing the answer. Moved from Stadion's src/port/language_prompt.cpp and Diaulos's
 * src/port/launcher.cpp, which had each written their own. */
#ifndef HIPPODROME_LANGUAGE_PROMPT_H
#define HIPPODROME_LANGUAGE_PROMPT_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The supported languages' codes, in the translation tables' column order (TRANSLATION.md). */
#define HU_LANGUAGE_COUNT 8
extern const char* const hu_language_codes[HU_LANGUAGE_COUNT]; /* en es jp pt de ko fr it */

/* The code above for a locale such as "ja_JP.UTF-8", "pt-BR" or "es" (ISO 639-1, any case; "ja" is the tables'
 * "jp"), "" for any other language. */
const char* hu_language_from_locale(const char* locale);
/* Whether `code` has an official Stadium ROM of its own (every supported language but pt and ko). */
bool hu_language_is_official(const char* code);

typedef enum hu_language_prompt_kind {
    HU_LANGUAGE_PROMPT_NONE = 0,
    /* the locale has its own ROM, which the port can load: an AI translation now, its official script with that
     * region's ROM (LANGUAGE_PROMPT_OFFICIAL) */
    HU_LANGUAGE_PROMPT_OFFICIAL = 1,
    /* pt, ko: only the AI translation (LANGUAGE_PROMPT_UNOFFICIAL) */
    HU_LANGUAGE_PROMPT_UNOFFICIAL = 2,
    /* the locale has its own ROM, but the port cannot load it yet: the AI translation only
     * (LANGUAGE_PROMPT_OFFICIAL_UNSUPPORTED) */
    HU_LANGUAGE_PROMPT_OFFICIAL_UNSUPPORTED = 3,
} hu_language_prompt_kind;

/* The prompt for system language `locale` while the game's text is in `game` (both codes above, "" unknown): none
 * when they are the same or the locale is not supported. `loads_official_rom`: whether the port can draw its text
 * from the locale's own ROM. Whether the prompt was answered before is the port's to check. */
hu_language_prompt_kind hu_language_prompt_kind_for(const char* locale, const char* game, bool loads_official_rom);

/* The string id of the prompt's first paragraph for `kind` (LANGUAGE_PROMPT_OFFICIAL / _UNOFFICIAL /
 * _OFFICIAL_UNSUPPORTED), NULL for none. */
const char* hu_language_prompt_text_id(hu_language_prompt_kind kind);

/* Fills a prompt string's placeholders into `out` (`size` bytes, always terminated): {rom} and {locale} with those
 * languages' names in the string's language, {a_rom} with the English "a"/"an" and the ROM language's name. NULL names
 * are left as they are. Returns the length the whole result needs (like snprintf). */
size_t hu_language_prompt_format(const char* text, const char* rom_name, const char* locale_name, char* out,
                                 size_t size);

#ifdef __cplusplus
}
#endif

#endif
