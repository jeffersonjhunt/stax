/* say.h: a line on the console, and the same line on COM1 for the tests.
 *
 * From OODOS 2.13 COM1 is a terminal of its own: what a program started on the screen prints stays on the screen,
 * and oo2-test reads only COM1. An ESC _ string still reaches COM1 (terminals hide it), so a line a test waits for
 * is said with this: printed as before, and sent again as an ESC _ string. As oocs's examples/starter does. */
#ifndef STAX_SAY_H
#define STAX_SAY_H

/* printf's format and arguments; the line ends here (no "\n" in fmt). At most 159 characters. */
void say(const char *fmt, ...);

/* The same, on the errors stream (stderr), for a line that says something went wrong. */
void say_err(const char *fmt, ...);

#endif
