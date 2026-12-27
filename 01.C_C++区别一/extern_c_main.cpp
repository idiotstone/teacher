// C++ code that calls a function from the C library mylib.c.
//
// Build steps:
//   gcc -c mylib.c -o mylib.o
//   g++ extern_c_main.cpp mylib.o -o extern_c_demo
//
// Error version (link error):
//   g++ -DUSE_NO_EXTERN_C extern_c_main.cpp mylib.o -o extern_c_demo
#include <iostream>

/*
 * Demo switch:
 *   - #define USE_NO_EXTERN_C enabled -> add is declared as a plain C++ function, link error
 *   - comment out the line below       -> add is declared through mylib.h with extern "C", links and runs
 * You can also leave this line commented and pass -DUSE_NO_EXTERN_C on the command line.
 */
// #define USE_NO_EXTERN_C

#ifdef USE_NO_EXTERN_C

// Treated as a C++ function: the compiler mangles it and looks for _Z3addii,
// but mylib.o only contains the symbol `add`.
int add(int a, int b);

#else

// mylib.h wraps the declaration in extern "C": the compiler looks for the symbol `add`.
// #include "mylib.h"

#ifdef __cplusplus
extern "C" {
#endif

int add(int a, int b);

#ifdef __cplusplus
}
#endif

#endif

int main()
{
    std::cout << "add(1, 2) = " << add(1, 2) << std::endl;
    return 0;
}
