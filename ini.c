#include "ini.h"
#include <ctype.h>
#include <string.h>

static void copy_trimmed_bounded(char *dst, size_t dst_size, const char *src, size_t len) {
    if (dst_size == 0) {
        return;
    }
    size_t start = 0;
    while (start < len && isspace((unsigned char)src[start])) {
        start++;
    }
    size_t end = len;
    while (end > start && isspace((unsigned char)src[end - 1])) {
        end--;
    }
    size_t trimmed_len = end - start;
    size_t n = trimmed_len < (dst_size - 1) ? trimmed_len : (dst_size - 1);
    if (n > 0) {
        memcpy(dst, src + start, n);
    }
    dst[n] = '\0';
}

int ini_parse_string(const char *data, ini_callback cb, void *user) {
    if (!data) {
        return -1;
    }
    char section[INI_MAX_SECTION];
    section[0] = '\0';
    int errors = 0;
    const char *p = data;

    while (*p != '\0') {
        const char *eol = strchr(p, '\n');
        /* raw_line_len always measures exact bytes to '\n' or '\0' so p strictly advances. */
        size_t raw_line_len = eol ? (size_t)(eol - p) : strlen(p);

        size_t start = 0;
        while (start < raw_line_len && isspace((unsigned char)p[start])) {
            start++;
        }
        size_t end = raw_line_len;
        while (end > start && isspace((unsigned char)p[end - 1])) {
            end--;
        }

        const char *line = p + start;
        size_t line_len = end - start;

        if (line_len > 0 && line[0] != '#' && line[0] != ';') {
            if (line[0] == '[') {
                if (line_len >= 2 && line[line_len - 1] == ']') {
                    copy_trimmed_bounded(section, sizeof(section), line + 1, line_len - 2);
                } else {
                    errors++;
                }
            } else {
                const char *eq = (const char *)memchr(line, '=', line_len);
                if (eq != NULL) {
                    char key[INI_MAX_KEY];
                    char val[INI_MAX_VAL];
                    size_t klen = (size_t)(eq - line);
                    size_t vlen = line_len - klen - 1;
                    copy_trimmed_bounded(key, sizeof(key), line, klen);
                    copy_trimmed_bounded(val, sizeof(val), eq + 1, vlen);
                    if (key[0] != '\0') {
                        if (cb != NULL) {
                            cb(section, key, val, user);
                        }
                    } else {
                        errors++;
                    }
                } else {
                    errors++;
                }
            }
        }

        p = eol ? (eol + 1) : (p + raw_line_len);
    }
    return errors;
}
