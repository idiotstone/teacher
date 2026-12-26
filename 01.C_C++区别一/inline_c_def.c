/*
 * Provides the external definition of twice() for the whole program.
 * Exactly one .c file should do this.
 *
 * Look at the symbols (twice is now defined here):
 *   gcc -std=c99 -O0 -c inline_c_def.c -o inline_c_def.o
 *   nm inline_c_def.o | grep twice
 */
#include "inline_c.h"

/* A declaration with extern turns the inline definition above into an external definition. */
extern inline int twice(int x);
