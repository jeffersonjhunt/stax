/* say.c: a line on the console, and the same line on COM1 for the tests (say.h).
 *
 * MIT licence: see TRADEMARKS.md. */
#include <stdarg.h>
#include <stdio.h>
#include "say.h"

void say(const char *fmt, ...)
{
    static char line[160];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    printf("%s\n\033_%s\r\n\033\\", line, line);
    fflush(stdout);
}
