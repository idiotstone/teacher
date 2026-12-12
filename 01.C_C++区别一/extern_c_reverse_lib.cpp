// A C++ "library" that is meant to be called from C code (see extern_c_reverse_main.c).
//
// Compile (object file only): g++ -c extern_c_reverse_lib.cpp -o extern_c_reverse_lib.o
// Check the symbol:           nm extern_c_reverse_lib.o
//
// Error version (the C caller cannot link to it):
//   g++ -DUSE_NO_EXTERN_C -c extern_c_reverse_lib.cpp -o extern_c_reverse_lib.o

/*
 * Demo switch:
 *   - #define USE_NO_EXTERN_C enabled -> plain C++ function, symbol is _Z3addii
 *   - comment out the line below       -> extern "C" function, symbol is add
 * You can also leave this line commented and pass -DUSE_NO_EXTERN_C on the command line.
 */
// #define USE_NO_EXTERN_C

#ifdef USE_NO_EXTERN_C

int add(int a, int b)

#else

extern "C" int add(int a, int b)

#endif
{
    return a + b;
}
