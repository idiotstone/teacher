/*
 * Use -O0 on purpose: at -O2 the compiler may expand the call inline, and then the link
 * succeeds even though no external definition exists, which hides the problem.
 *
 * Look at the symbols (twice is only referenced, never defined here):
 *   gcc -std=c99 -O0 -c inline_c_main.c -o inline_c_main.o
 *   nm inline_c_main.o | grep twice
 *
 * Link by itself (link error: undefined reference to twice):
 *   gcc -std=c99 -O0 inline_c_main.c -o inline_c_demo
 *
 * Link together with inline_c_def.c (works):
 *   gcc -std=c99 -O0 inline_c_main.c inline_c_def.c -o inline_c_demo
 *   ./inline_c_demo
 */
#include <stdio.h>
#include "inline_c.h"

int main(void)
{
    printf("twice(3) = %d\n", twice(3));
    return 0;
}
