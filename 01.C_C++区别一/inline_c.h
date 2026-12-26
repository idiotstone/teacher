/* Header with a C99 inline function. */
#ifndef INLINE_C_H
#define INLINE_C_H

/*
 * In C99 this is only an "inline definition".
 * It does NOT provide an external definition that the linker can use.
 */
inline int twice(int x)
{
    return x * 2;
}

#endif
