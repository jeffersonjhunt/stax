/* staxhold.c: STAXHOLD, another program that has the sound card, so that the game's snd_open is refused
 * (test/held.test). Run it in the background; it never ends.
 *
 * MIT licence: see TRADEMARKS.md. */
#include <stdio.h>
#include <os.h>
#include "say.h"

int main(void)
{
    if (snd_open()) {
        say("staxhold: error: no sound card");
        return 1;
    }
    say("staxhold: the card is held");
    for (;;) tm_sleep(1000);
}
