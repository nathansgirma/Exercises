#include <stdio.h>
#include <stdarg.h>
#include "debug.h"

static int stored_level = 0;

void set_debug_level(int debug_level)
{
    stored_level = debug_level;
}

int dprintf(int debug_level, const char *fmt, ...)
{
    va_list args;
    int count = 0;

    if (debug_level <= stored_level) {
        fprintf(stderr, "[DBG%d] ", debug_level);
        va_start(args, fmt);
        count = vfprintf(stderr, fmt, args);
        va_end(args);
    }

    return count;
}