#include <stddef.h>
#include <stdlib.h>

#include "llrb/set.h"

LLRB_SET_DEFINE(i, int, llrb_compare_i)
LLRB_SET_DEFINE(u, unsigned int, llrb_compare_u)
LLRB_SET_DEFINE(ll, long long int, llrb_compare_ll)
LLRB_SET_DEFINE(f, float, llrb_compare_f)
LLRB_SET_DEFINE(d, double, llrb_compare_d)
LLRB_SET_DEFINE(c, char, llrb_compare_c)
LLRB_SET_DEFINE(s, char*, llrb_compare_s)
LLRB_SET_DEFINE(v, void*, llrb_compare_v)
