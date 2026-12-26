// Compile: gcc overload_need_c.c -o overload_need_c
#include <stdio.h>

/*
 * C has no function overloading: every function needs a unique name.
 * To add different types, the type has to be written into the function name.
 */
int add_int(int a, int b)
{
    return a + b;
}

long add_long(long a, long b)
{
    return a + b;
}

double add_double(double a, double b)
{
    return a + b;
}

// Different number of parameters also needs a different name.
int add_int3(int a, int b, int c)
{
    return a + b + c;
}

int main(void)
{
    printf("add_int(1, 2) = %d\n", add_int(1, 2));
    printf("add_long(100000L, 200000L) = %ld\n", add_long(100000L, 200000L));
    printf("add_double(1.5, 2.5) = %.1f\n", add_double(1.5, 2.5));
    printf("add_int3(1, 2, 3) = %d\n", add_int3(1, 2, 3));

    // The caller must pick the right name by hand. Picking the wrong one still compiles,
    // but the arguments are silently converted: add_int(1.5, 2.5) becomes add_int(1, 2) = 3.
    printf("add_int(1.5, 2.5) = %d\n", add_int(1.5, 2.5));
    return 0;
}
