#pragma once
#include <stdint.h>

static inline uint32_t be32(uint32_t x) {
    return __builtin_bswap32(x);
}