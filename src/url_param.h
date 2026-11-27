#ifndef GARLIC_URL_PARAM_H
#define GARLIC_URL_PARAM_H

#include <stdlib.h>
#include <string.h>

static void url_param_decode(const char *src, char *dst, size_t dst_sz) {
    size_t n = 0;
    if (!dst_sz) return;
    while (src && *src && *src != '&' && n + 1 < dst_sz) {
        if (*src == '%' && src[1] && src[2]) {
            char hex[3] = {src[1], src[2], 0};
            dst[n++] = (char)strtol(hex, NULL, 16);
            src += 3;
        } else if (*src == '+') {
            dst[n++] = ' ';
            src++;
        } else {
            dst[n++] = *src++;
        }
    }
    dst[n] = 0;
}

static int url_param_get(const char *url, const char *key, char *dst, size_t dst_sz) {
    const char *q = strchr(url, '?');
    size_t klen = strlen(key);
    while (q) {
        q++;
        if (strncmp(q, key, klen) == 0 && q[klen] == '=') {
            url_param_decode(q + klen + 1, dst, dst_sz);
            return 1;
        }
        q = strchr(q, '&');
    }
    return 0;
}

#endif
