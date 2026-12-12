// Defines a global const variable. Used together with const_link_main.c.
//
// Look at the symbol (C: R = global, C++: r = local to this file):
//   gcc -c const_link_def.c -o const_link_def_c.o
//   nm const_link_def_c.o | grep limit
//   g++ -x c++ -c const_link_def.c -o const_link_def_cpp.o
//   nm const_link_def_cpp.o | grep limit

/*
 * Demo switch (only matters when compiled as C++):
 *   - #define USE_EXTERN_CONST enabled -> extern const, external linkage, links in C++ too
 *   - comment out the line below        -> plain const, internal linkage in C++, link error
 * You can also leave this line commented and pass -DUSE_EXTERN_CONST on the command line.
 */
// #define USE_EXTERN_CONST

#ifdef USE_EXTERN_CONST

// With an explicit extern, the C++ compiler gives the variable external linkage.
extern const int limit = 100;

#else

// C: external linkage by default.  C++: internal linkage by default (like static).
const int limit = 100;

#endif
