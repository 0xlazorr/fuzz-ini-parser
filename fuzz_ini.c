#include "ini.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FUZZ_INPUT (256u * 1024u)

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (!data || size > MAX_FUZZ_INPUT) {
        return 0;
    }
    char *buf = (char *)malloc(size + 1u);
    if (!buf) {
        return 0;
    }
    if (size > 0) {
        memcpy(buf, data, size);
    }
    buf[size] = '\0';
    (void)ini_parse_string(buf, NULL, NULL);
    free(buf);
    return 0;
}
