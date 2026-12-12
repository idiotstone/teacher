// Wrong examples for the three reference rules.
//
// Demo switches (enable one at a time, or pass -D on the command line):
//   ERR_UNINIT -> rule 1: a reference must be initialized, compile error
//   ERR_REBIND -> rule 2: a reference cannot be rebound, compile error
//   ERR_NULL   -> rule 3: there is no null reference, compile error
// With all of them commented out, the program compiles and runs normally.
//
// Compile and run (normal version):
//   g++ reference_errors.cpp -o reference_errors
//   ./reference_errors
//
// Trigger an error:
//   g++ -DERR_UNINIT reference_errors.cpp -o reference_errors
//   g++ -DERR_REBIND reference_errors.cpp -o reference_errors
//   g++ -DERR_NULL reference_errors.cpp -o reference_errors
//
// Expected output (normal version):
//   a = 1, b = 2, r = 1
#include <cstdio>

// #define ERR_UNINIT
// #define ERR_REBIND
// #define ERR_NULL

int main()
{
    int a = 1;
    int b = 2;
    int &r = a;

#ifdef ERR_UNINIT
    // Rule 1: a reference must be initialized when it is declared.
    // Error: 'r1' declared as reference but not initialized.
    int &r1;
#endif

#ifdef ERR_REBIND
    // Rule 2: a reference cannot be rebound to another object.
    // Error: &r is not an lvalue, so it cannot be assigned to.
    // (Writing r = b is legal, but it assigns the value of b to a, it does not rebind.)
    &r = b;
#endif

#ifdef ERR_NULL
    // Rule 3: there is no null reference, a reference must refer to a real object.
    // Error: a non-const reference cannot bind to nullptr.
    int &r3 = nullptr;
#endif

    std::printf("a = %d, b = %d, r = %d\n", a, b, r);
    return 0;
}
