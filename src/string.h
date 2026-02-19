#pragma once

#include <stddef.h>
#include <stdbool.h>

size_t strlen(const char* s);
size_t strncmp(const char* s1, const char* s2, size_t count);
bool startswith(const char* s, const char* prefix);