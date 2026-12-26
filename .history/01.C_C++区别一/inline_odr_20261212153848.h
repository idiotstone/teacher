
// Header with a function DEFINITION (not just a declaration).
// It is included by two different .cpp files, so the definition appears twice in the program.
#ifndef INLINE_ODR_H
#define INLINE_ODR_H

/*
 * Demo switch:
 *   - #define USE_NO_INLINE enabled -> plain function definition, link error (multiple definition)
 *   - comment out the line below   -> inline function definition, links and runs
 * You can also leave this line commented and pass -DUSE_NO_INLINE on the command line.
 */
// #define USE_NO_INLINE

#ifdef USE_NO_INLINE
if defin

// Every .cpp that includes this header emits its own external definition of twice().
int twice(int x)
{
    return x * 2;
}

#else

// inline: identical definitions in several .cpp files are allowed.
inline int twice(int x)
{
    return x * 2;
}

#endif

#endif
