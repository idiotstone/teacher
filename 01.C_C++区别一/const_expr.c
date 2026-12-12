// The same source file, compiled as C and as C++.
//
// As C (compile error: case label is not a constant expression):
//   gcc const_expr.c -o const_expr
//
// As C++ (compiles and runs, prints "x equals N"):
//   g++ -x c++ const_expr.c -o const_expr
#include <stdio.h>

// In C++ this is a compile-time constant. In C it is only a read-only variable.
const int N = 2;

int main(void)
{
    int x = 2;

    switch (x) {
    case N:     // C++: OK.  C: error, N is not a constant expression.
        printf("x equals N\n");
        break;
    default:
        printf("other\n");
        break;
    }
    return 0;
}
