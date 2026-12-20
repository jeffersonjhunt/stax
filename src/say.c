/* say.c: a line on the console, and the same line on COM1 for the tests (say.h).
 *
 * MIT licence: see TRADEMARKS.md. */
#include <stdarg.h>
#include <stdio.h>
#include "say.h"

static char line[160];

static void out(FILE *to)
{
    fprintf(to, "%s\n\033_%s\r\n\033\\", line, line);
    fflush(to);
}

void say(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    out(stdout);
}

void say_err(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    out(stderr);
}
