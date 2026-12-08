#include <stdint.h>
#include <string.h>

#include "llrb/tree.h"

// 기본 비교 함수
#define LLRB_COMPARE_VALUE(name, T)                                                                 \
    int llrb_compare_##name(const void* a, const void* b)                                           \
    {                                                                                               \
        T x = *(const T*) a;                                                                        \
        T y = *(const T*) b;                                                                        \
                                                                                                    \
        return (x > y) - (x < y);                                                                   \
    }

LLRB_COMPARE_VALUE(i, int)
LLRB_COMPARE_VALUE(u, unsigned int)
LLRB_COMPARE_VALUE(ll, long long int)
LLRB_COMPARE_VALUE(f, float)
LLRB_COMPARE_VALUE(d, double)
LLRB_COMPARE_VALUE(c, char)

int llrb_compare_s(const void* a, const void* b)
{
    return strcmp(*(char* const*) a, *(char* const*) b);
}

int llrb_compare_v(const void* a, const void* b)
{
    uintptr_t x = (uintptr_t) *(void* const*) a;
    uintptr_t y = (uintptr_t) *(void* const*) b;

    return (x > y) - (x < y);
}
