#include <stdio.h>

/*
 * Demo switch 1: default parameter value
 *   - #define USE_DEFAULT_ARG enabled  -> default-value version, C compiler reports an error
 *   - comment out the line below       -> normal version, compiles and runs
 * You can also leave this line commented and pass -DUSE_DEFAULT_ARG on the command line.
 */
// #define USE_DEFAULT_ARG

/*
 * Demo switch 2: alternative to default parameter values in C
 *   - #define USE_ALT_MACRO enabled -> a macro fills in the default argument
 * It only takes effect when USE_DEFAULT_ARG is NOT defined.
 * You can also leave this line commented and pass -DUSE_ALT_MACRO on the command line.
 */
// #define USE_ALT_MACRO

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

#ifdef USE_ALT_MACRO

/* Alternative: macro supplies the default value of b. */
#define ADD1(a) add((a), 10)

#endif

#endif

int main(void)
{
#if defined(USE_DEFAULT_ARG)
    /* In C++ this call would use b = 10; in C it never gets this far. */
    printf("%d\n", add(1));
#elif defined(USE_ALT_MACRO)
    printf("%d\n", ADD1(1));
#else
    /* The caller must pass every argument explicitly. */
    printf("%d\n", add(1, 10));
#endif
    return 0;
}
