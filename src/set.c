#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "llrb/set.h"

// 기본 비교 함수
#define LLRB_SET_COMPARE_VALUE(name, T)                                                             \
    static int llrb_set_compare_##name(const void* a, const void* b)                                \
    {                                                                                               \
        T x = *(const T*) a;                                                                        \
        T y = *(const T*) b;                                                                        \
                                                                                                    \
        return (x > y) - (x < y);                                                                   \
    }

LLRB_SET_COMPARE_VALUE(i, int)
LLRB_SET_COMPARE_VALUE(u, unsigned int)
LLRB_SET_COMPARE_VALUE(ll, long long int)
LLRB_SET_COMPARE_VALUE(f, float)
LLRB_SET_COMPARE_VALUE(d, double)
LLRB_SET_COMPARE_VALUE(c, char)

static int llrb_set_compare_s(const void* a, const void* b)
{
    return strcmp(*(char* const*) a, *(char* const*) b);
}

static int llrb_set_compare_v(const void* a, const void* b)
{
    uintptr_t x = (uintptr_t) *(void* const*) a;
    uintptr_t y = (uintptr_t) *(void* const*) b;

    return (x > y) - (x < y);
}

LLRB_SET_DEFINE(i, int, llrb_set_compare_i)
LLRB_SET_DEFINE(u, unsigned int, llrb_set_compare_u)
LLRB_SET_DEFINE(ll, long long int, llrb_set_compare_ll)
LLRB_SET_DEFINE(f, float, llrb_set_compare_f)
LLRB_SET_DEFINE(d, double, llrb_set_compare_d)
LLRB_SET_DEFINE(c, char, llrb_set_compare_c)
LLRB_SET_DEFINE(s, char*, llrb_set_compare_s)
LLRB_SET_DEFINE(v, void*, llrb_set_compare_v)
