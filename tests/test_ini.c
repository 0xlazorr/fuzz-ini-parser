#include "ini.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int count;
    char last_sec[INI_MAX_SECTION];
    char last_key[INI_MAX_KEY];
    char last_val[INI_MAX_VAL];
} capture_t;

static void on_pair(const char *sec, const char *key, const char *val, void *user) {
    capture_t *c = (capture_t *)user;
    c->count++;
    snprintf(c->last_sec, sizeof(c->last_sec), "%s", sec);
    snprintf(c->last_key, sizeof(c->last_key), "%s", key);
    snprintf(c->last_val, sizeof(c->last_val), "%s", val);
}

int main(void) {
    capture_t cap;
    memset(&cap, 0, sizeof(cap));

    int errs = ini_parse_string("[server]\n host = 127.0.0.1 \nport=8080\n", on_pair, &cap);
    assert(errs == 0);
    assert(cap.count == 2);
    assert(strcmp(cap.last_sec, "server") == 0);
    assert(strcmp(cap.last_key, "port") == 0);
    assert(strcmp(cap.last_val, "8080") == 0);

    /* Control characters at EOF without newline must terminate cleanly */
    assert(ini_parse_string("\x0b\x0c", on_pair, &cap) == 0);

    /* Oversized key/value must truncate safely without buffer overflow */
    char long_line[512];
    memset(long_line, 'A', 200);
    long_line[200] = '=';
    memset(long_line + 201, 'B', 300);
    long_line[501] = '\0';
    assert(ini_parse_string(long_line, on_pair, &cap) == 0);
    assert(strlen(cap.last_key) == INI_MAX_KEY - 1);
    assert(strlen(cap.last_val) == INI_MAX_VAL - 1);

    printf("All C INI tests passed.\n");
    return 0;
}
