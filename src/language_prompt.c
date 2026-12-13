/* The first-boot language prompt's choice and placeholders (hippodrome/language_prompt.h). */
#include "hippodrome/language_prompt.h"

#include <string.h>

const char* const hu_language_codes[HU_LANGUAGE_COUNT] = { "en", "es", "jp", "pt", "de", "ko", "fr", "it" };

static char lower(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

const char* hu_language_from_locale(const char* locale) {
    char lang[4];
    size_t n = 0;

    if (locale == NULL) {
        return "";
    }
    while (locale[n] != '\0' && strchr("_-.@", locale[n]) == NULL) {
        if (n >= sizeof lang - 1) {
            return "";
        }
        lang[n] = lower(locale[n]);
        n++;
    }
    lang[n] = '\0';
    if (strcmp(lang, "ja") == 0) {
        return "jp";
    }
    for (int i = 0; i < HU_LANGUAGE_COUNT; i++) {
        if (strcmp(lang, hu_language_codes[i]) == 0) {
            return hu_language_codes[i];
        }
    }
    return "";
}

static bool is_code(const char* code) {
    for (int i = 0; code != NULL && i < HU_LANGUAGE_COUNT; i++) {
        if (strcmp(code, hu_language_codes[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool hu_language_is_official(const char* code) {
    return is_code(code) && strcmp(code, "pt") != 0 && strcmp(code, "ko") != 0;
}

hu_language_prompt_kind hu_language_prompt_kind_for(const char* locale, const char* game, bool loads_official_rom) {
    if (!is_code(locale) || (game != NULL && strcmp(locale, game) == 0)) {
        return HU_LANGUAGE_PROMPT_NONE;
    }
    if (!hu_language_is_official(locale)) {
        return HU_LANGUAGE_PROMPT_UNOFFICIAL;
    }
    return loads_official_rom ? HU_LANGUAGE_PROMPT_OFFICIAL : HU_LANGUAGE_PROMPT_OFFICIAL_UNSUPPORTED;
}

const char* hu_language_prompt_text_id(hu_language_prompt_kind kind) {
    switch (kind) {
        case HU_LANGUAGE_PROMPT_OFFICIAL:
            return "LANGUAGE_PROMPT_OFFICIAL";
        case HU_LANGUAGE_PROMPT_UNOFFICIAL:
            return "LANGUAGE_PROMPT_UNOFFICIAL";
        case HU_LANGUAGE_PROMPT_OFFICIAL_UNSUPPORTED:
            return "LANGUAGE_PROMPT_OFFICIAL_UNSUPPORTED";
        default:
            return NULL;
    }
}

/* appends `s` (n bytes) to out, counting what does not fit */
static void put(char* out, size_t size, size_t* len, const char* s, size_t n) {
    if (*len < size) {
        size_t room = size - 1 - *len;
        memcpy(out + *len, s, n < room ? n : room);
    }
    *len += n;
}

size_t hu_language_prompt_format(const char* text, const char* rom_name, const char* locale_name, char* out,
                                 size_t size) {
    size_t len = 0;

    if (out == NULL) {
        size = 0;
    }
    while (text != NULL && *text != '\0') {
        if (rom_name != NULL && strncmp(text, "{a_rom}", 7) == 0) {
            const bool vowel = rom_name[0] != '\0' && strchr("AEIOUaeiou", rom_name[0]) != NULL;
            put(out, size, &len, vowel ? "an " : "a ", vowel ? 3 : 2);
            put(out, size, &len, rom_name, strlen(rom_name));
            text += 7;
        } else if (rom_name != NULL && strncmp(text, "{rom}", 5) == 0) {
            put(out, size, &len, rom_name, strlen(rom_name));
            text += 5;
        } else if (locale_name != NULL && strncmp(text, "{locale}", 8) == 0) {
            put(out, size, &len, locale_name, strlen(locale_name));
            text += 8;
        } else {
            put(out, size, &len, text, 1);
            text++;
        }
    }
    if (size > 0) {
        out[len < size ? len : size - 1] = '\0';
    }
    return len;
}
