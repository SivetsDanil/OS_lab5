#ifndef CONVERT_H
#define CONVERT_H

#include <limits.h>
#include <stdlib.h>

static inline char* convert(long x, unsigned base) {
    char digits[sizeof(long) * CHAR_BIT + 2];
    size_t len = 0;
    unsigned long value = (unsigned long)x;
    if (x < 0) value = 0UL - value;
    do {
        digits[len++] = (char)('0' + value % base);
        value /= base;
    } while (value);
    if (x < 0) digits[len++] = '-';
    char* result = malloc(len + 1);
    if (!result) return NULL;
    for (size_t i = 0; i < len; i++) result[i] = digits[len - 1 - i];
    result[len] = '\0';
    return result;
}

#endif
