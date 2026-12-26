#include <stdio.h>

/* Compile error: C does not support default parameter values. */
int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    /* In C++ this call would use b = 10; in C it never gets this far. */
    printf("%d\n", add(1, 10));
    return 0;
}
