// C code that calls a function written in C++ (extern_c_reverse_lib.cpp).
//
// Build steps:
//   g++ -c extern_c_reverse_lib.cpp -o extern_c_reverse_lib.o
//   gcc extern_c_reverse_main.c extern_c_reverse_lib.o -o extern_c_reverse_demo
//
// The C compiler looks for the symbol `add`. It only exists in the object file
// when the C++ definition is written as extern "C".
#include <stdio.h>

int add(int a, int b);

int main(void)
{
    printf("add(1, 2) = %d\n", add(1, 2));
    return 0;
}
