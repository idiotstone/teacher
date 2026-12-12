// A "C library": compiled by the C compiler, so the symbol name is plain `add` (no name mangling).
// Compile (object file only): gcc -c mylib.c -o mylib.o
// Check the symbol:          nm mylib.o
#include "mylib.h"

int add(int a, int b)
{
    return a + b;
}
