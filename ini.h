#ifndef INI_H
#define INI_H

#include <stddef.h>

#define INI_MAX_SECTION 64
#define INI_MAX_KEY 64
#define INI_MAX_VAL 128

typedef void (*ini_callback)(const char *section, const char *key, const char *val, void *user);

/* Parse NUL-terminated INI text. Returns 0 on clean parse, or count of malformed lines skipped. */
int ini_parse_string(const char *data, ini_callback cb, void *user);

#endif
