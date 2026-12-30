#include "cbase.h"

#if defined(__INCLUDE_LEVEL__) && (__INCLUDE_LEVEL__ == 0)
#define MEMFUN memcpy
#endif

void
CAT(MEMFUN, 64)(void *dest, void *source, int64 n) {
    if (DEBUGGING) {
        if (n < 0) {
            error("Error: Invalid n = %lld\n", n);
            fatal(EXIT_FAILURE);
        }

        ASSERT(dest != NULL);
        ASSERT(source != NULL);

        if ((ullong)n >= (ullong)SIZE_MAX) {
            error("Error: n (%lld) is bigger than SIZEMAX\n", n);
            fatal(EXIT_FAILURE);
        }
    }

    if (n <= 0) {
        return;
    }

    MEMFUN(dest, source, (size_t)n);
    return;
}

#undef MEMFUN
