#include "string.h"

size_t strlen(const char* s) {
    size_t size = 0;

    while(*s) {
        size++;
        s++;
    }

    return size;
}

size_t strncmp(const char* s1, const char* s2, size_t count) {
    while (count--) {
        unsigned char c1 = (unsigned char)*s1++;
        unsigned char c2 = (unsigned char)*s2++;

        if (c1 != c2)
            return c1 - c2;

        if (c1 == '\0')  // both are \0
            return 0;
    }
    return 0;
}

bool startswith(const char* s, const char* prefix) {
    size_t count = strlen(prefix);

    if (strlen(s) < count) return false;

    return strncmp(s, prefix, count) == 0;
}