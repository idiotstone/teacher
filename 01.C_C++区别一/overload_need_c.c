// Compile: gcc overload_need_c.c -o overload_need_c
#include <stdio.h>

/*
 * C has no function overloading: every function needs a unique name.
 * To add different types, the type has to be written into the function name.
 */
int add(int a, int b, int c)
{
    return a + b;
}

int main(void)
{

    // The caller must pick the right name by hand. Picking the wrong one still compiles,
    // but the arguments are silently converted: add_int(1.5, 2.5) becomes add_int(1, 2) = 3.
    return 0;
}
