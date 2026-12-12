#include <stdio.h>

/*
 * Demo switch:
 *   - #define USE_DEFAULT_ARG enabled  -> default-value version, C compiler reports an error
 *   - comment out the line below       -> normal version, compiles and runs
 * You can also leave this line commented and pass -DUSE_DEFAULT_ARG on the command line.
 */
// #define USE_DEFAULT_ARG

#ifdef USE_DEFAULT_ARG

/* Compile error in C: C does not support default parameter values. */
int add(int a, int b = 10)
{
    return a + b;
}

#else

/* Normal version: every parameter has no default value. */
int add(int a, int b)
{
    return a + b;
}

#endif

int main(void)
{
#ifdef USE_DEFAULT_ARG
    /* In C++ this call would use b = 10; in C it never gets this far. */
    printf("%d\n", add(1));
#else
    /* The caller must pass every argument explicitly. */
    printf("%d\n", add(1, 10));
#endif
    return 0;
}
