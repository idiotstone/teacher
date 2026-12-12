// The same source file, compiled as C and as C++.
//
// As C (compiles with a warning, prints "*p = 10"):
//   gcc const_ptr.c -o const_ptr
//
// As C++ (compile error: invalid conversion from const int* to int*):
//   g++ -x c++ const_ptr.c -o const_ptr
#include <stdio.h>

int main(void)
{
    const int c = 10;

    // C: only a warning, the const qualifier is silently dropped.
    // C++: error, a pointer to const cannot be converted to a pointer to non-const.
    int *p = &c;

    // Only reading through p here. Writing *p = 20 would be undefined behavior in both languages.
    printf("*p = %d\n", *p);
    return 0;
}
