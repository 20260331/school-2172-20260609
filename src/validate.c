#include "validate.h"

#include <ctype.h>
#include <string.h>

#include "types.h"

static int utf8_next_codepoint(const unsigned char *s, unsigned int *cp, int *len) {
    unsigned char b0 = s[0];
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    if (b0 < 0x80) {
        *cp = b0;
        *len = 1;
        return 1;
    }

    if ((b0 & 0xE0) == 0xC0) {
        b1 = s[1];
        if ((b1 & 0xC0) != 0x80) {
            return 0;
        }
        *cp = ((unsigned int)(b0 & 0x1F) << 6) | (unsigned int)(b1 & 0x3F);
        *len = 2;
        return *cp >= 0x80;
    }

    if ((b0 & 0xF0) == 0xE0) {
        b1 = s[1];
        b2 = s[2];
        if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80) {
            return 0;
        }
        *cp = ((unsigned int)(b0 & 0x0F) << 12) |
              ((unsigned int)(b1 & 0x3F) << 6) | (unsigned int)(b2 & 0x3F);
        *len = 3;
        return *cp >= 0x800;
    }

    if ((b0 & 0xF8) == 0xF0) {
        b1 = s[1];
        b2 = s[2];
        b3 = s[3];
        if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80) {
            return 0;
        }
        *cp = ((unsigned int)(b0 & 0x07) << 18) |
              ((unsigned int)(b1 & 0x3F) << 12) |
              ((unsigned int)(b2 & 0x3F) << 6) | (unsigned int)(b3 & 0x3F);
        *len = 4;
        return *cp >= 0x10000 && *cp <= 0x10FFFF;
    }

    return 0;
}

int is_valid_score(double score) { return score >= 0.0 && score <= 100.0; }

int is_valid_id(const char *s) {
    size_t i;
    size_t len = strlen(s);

    if (len == 0 || len >= ID_LEN) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)s[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }

    return 1;
}

int is_non_blank_text(const char *s) {
    size_t i;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) {
            return 1;
        }
    }
    return 0;
}

int is_valid_gender(const char *s) {
    return strcmp(s, "男") == 0 || strcmp(s, "女") == 0 || strcmp(s, "其他") == 0;
}

int is_valid_plain_text(const char *s) {
    const unsigned char *p = (const unsigned char *)s;

    if (!is_non_blank_text(s)) {
        return 0;
    }

    while (*p != '\0') {
        unsigned int cp = 0;
        int len = 0;

        if (!utf8_next_codepoint(p, &cp, &len)) {
            return 0;
        }

        if (cp <= 0x7F) {
            if (!(isalpha((unsigned char)cp) || cp == ' ')) {
                return 0;
            }
        } else {
            int is_cjk = (cp >= 0x3400 && cp <= 0x4DBF) ||
                         (cp >= 0x4E00 && cp <= 0x9FFF) ||
                         (cp >= 0xF900 && cp <= 0xFAFF);
            if (!is_cjk) {
                return 0;
            }
        }

        p += len;
    }

    return 1;
}

int contains_substr(const char *text, const char *kw) {
    return strstr(text, kw) != NULL;
}
