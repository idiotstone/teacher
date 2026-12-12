// const and pointer: what each combination locks.
//
// Compile and run:
//   g++ const_pointer.cpp -o const_pointer
//   ./const_pointer
//
// Expected output:
//   --- 1. int *p1: object and pointing can both change ---
//     after *p1 = 10: a = 10
//     after p1 = &b: *p1 = 2
//   --- 2. const int *p2: object is read-only through p2, pointing can change ---
//     *p2 = 10
//     after p2 = &b: *p2 = 2
//     after a = 20 directly: *p2 = 20
//   --- 3. int * const p3: pointing is fixed, object can change ---
//     after *p3 = 30: a = 30
//   --- 4. const int * const p4: both are fixed ---
//     *p4 = 30
//   --- 5. assignment between pointer types ---
//     const int *ro = &a: *ro = 30
//     const int *ro2 = &cx: *ro2 = 5
//
// To see each compile error, enable one macro below (or pass -D on the command line):
//   g++ -DERR_P2_WRITE const_pointer.cpp -o const_pointer
#include <cstdio>

// Enable one at a time:
// #define ERR_P2_WRITE            // *p2 = 5, writing through const int *
// #define ERR_P3_REBIND           // p3 = &b, rebinding int * const
// #define ERR_P4_WRITE            // *p4 = 5, writing through const int * const
// #define ERR_P4_REBIND           // p4 = &b, rebinding const int * const
// #define ERR_CONST_TO_NONCONST   // int *rw = &cx, dropping const

int main()
{
    int a = 1;
    int b = 2;

    // 1. plain pointer: nothing is locked
    std::printf("--- 1. int *p1: object and pointing can both change ---\n");
    int *p1 = &a;
    *p1 = 10;
    std::printf("  after *p1 = 10: a = %d\n", a);
    p1 = &b;
    std::printf("  after p1 = &b: *p1 = %d\n", *p1);

    // 2. const on the left of *: the object is locked (through this pointer)
    std::printf("--- 2. const int *p2: object is read-only through p2, pointing can change ---\n");
    const int *p2 = &a;
    std::printf("  *p2 = %d\n", *p2);
    p2 = &b;                 // OK: the pointer itself can point elsewhere
    std::printf("  after p2 = &b: *p2 = %d\n", *p2);
    a = 20;                  // OK: a itself is not const, only the path through p2 is read-only
    p2 = &a;
    std::printf("  after a = 20 directly: *p2 = %d\n", *p2);

#ifdef ERR_P2_WRITE
    // Error: assignment of read-only location '*p2'.
    *p2 = 5;
#endif

    // 3. const on the right of *: the pointer itself is locked
    std::printf("--- 3. int * const p3: pointing is fixed, object can change ---\n");
    int * const p3 = &a;     // must be initialized, it can never be assigned later
    *p3 = 30;
    std::printf("  after *p3 = 30: a = %d\n", a);

#ifdef ERR_P3_REBIND
    // Error: assignment of read-only variable 'p3'.
    p3 = &b;
#endif

    // 4. const on both sides: both are locked
    std::printf("--- 4. const int * const p4: both are fixed ---\n");
    const int * const p4 = &a;
    std::printf("  *p4 = %d\n", *p4);

#ifdef ERR_P4_WRITE
    // Error: assignment of read-only location '*p4'.
    *p4 = 5;
#endif

#ifdef ERR_P4_REBIND
    // Error: assignment of read-only variable 'p4'.
    p4 = &b;
#endif

    // 5. adding const is allowed, dropping const is not
    std::printf("--- 5. assignment between pointer types ---\n");
    const int *ro = &a;      // OK: int * -> const int * adds a restriction
    std::printf("  const int *ro = &a: *ro = %d\n", *ro);
    const int cx = 5;
    const int *ro2 = &cx;    // OK: a const object needs a const int *
    std::printf("  const int *ro2 = &cx: *ro2 = %d\n", *ro2);

#ifdef ERR_CONST_TO_NONCONST
    // Error: invalid conversion from 'const int*' to 'int*'.
    int *rw = &cx;
#endif

    return 0;
}
