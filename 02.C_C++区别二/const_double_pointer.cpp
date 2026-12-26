// const and double pointer (int **): which level each const locks.
//
// Compile and run:
//   g++ const_double_pointer.cpp -o const_double_pointer
//   ./const_double_pointer
//
// Expected output:
//   --- 1. int **pp: nothing is locked ---
//     after **pp = 10: a = 10
//     after *pp = pb: *pa = 2
//     after pp = &pb: **pp = 2
//   --- 2. const int **p1: **p1 is read-only ---
//     **p1 = 10
//     after *p1 = &b: **p1 = 2
//     after p1 = &cpb: **p1 = 10
//   --- 3. int * const *p2: *p2 is locked ---
//     after **p2 = 20: a = 20
//     after p2 = &pb: **p2 = 2
//   --- 4. int ** const p3: p3 itself is locked ---
//     after **p3 = 30: a = 30
//     after *p3 = pb: *pa = 2
//   --- 5. const int * const * const p4: all three locked ---
//     **p4 = 30
//   --- 6. adding const to int ** ---
//     const int * const *safe = pp: **safe = 30
//   --- 7. const char * const *: read-only array of strings ---
//     names[0] = alice
//     names[1] = bob
//
// To see each compile error, enable one macro below (or pass -D on the command line):
//   g++ -DERR_P1_WRITE const_double_pointer.cpp -o const_double_pointer
#include <cstdio>

// Enable one at a time:
// #define ERR_P1_WRITE        // **p1 = 5, writing through const int **
// #define ERR_P2_REBIND       // *p2 = pa, assigning *p2 of int * const *
// #define ERR_P3_REBIND       // p3 = &pb, rebinding int ** const
// #define ERR_ADD_CONST_BAD   // const int **bad = pp, unsafe conversion

// The function promises not to change the strings and not to change the pointers.
void print_names(const char * const *names, int n)
{
    for (int i = 0; i < n; i++) {
        std::printf("  names[%d] = %s\n", i, names[i]);
    }
}

int main()
{
    int a = 1;
    int b = 2;
    int *pa = &a;
    int *pb = &b;

    // 1. plain int **: three levels, nothing is locked
    std::printf("--- 1. int **pp: nothing is locked ---\n");
    int **pp = &pa;
    **pp = 10;                // level 3: change the int
    std::printf("  after **pp = 10: a = %d\n", a);
    *pp = pb;                 // level 2: pa now points to b
    std::printf("  after *pp = pb: *pa = %d\n", *pa);
    pa = &a;                  // restore pa
    pp = &pb;                 // level 1: pp now points to pb
    std::printf("  after pp = &pb: **pp = %d\n", **pp);

    // 2. const before int: the int (**p1) is locked
    std::printf("--- 2. const int **p1: **p1 is read-only ---\n");
    const int *cpa = &a;
    const int *cpb = &a;
    const int **p1 = &cpa;
    std::printf("  **p1 = %d\n", **p1);
    *p1 = &b;                 // OK: cpa now points to b
    std::printf("  after *p1 = &b: **p1 = %d\n", **p1);
    p1 = &cpb;                // OK: p1 now points to cpb
    std::printf("  after p1 = &cpb: **p1 = %d\n", **p1);

#ifdef ERR_P1_WRITE
    // Error: assignment of read-only location '**p1'.
    **p1 = 5;
#endif

    // 3. const after the first *: the first-level pointer (*p2) is locked
    std::printf("--- 3. int * const *p2: *p2 is locked ---\n");
    int * const *p2 = &pa;
    **p2 = 20;                // OK: the int can change
    std::printf("  after **p2 = 20: a = %d\n", a);
    p2 = &pb;                 // OK: p2 itself can point elsewhere
    std::printf("  after p2 = &pb: **p2 = %d\n", **p2);

#ifdef ERR_P2_REBIND
    // Error: assignment of read-only location '*p2'.
    *p2 = pa;
#endif

    // 4. const after the second *: the double pointer itself (p3) is locked
    std::printf("--- 4. int ** const p3: p3 itself is locked ---\n");
    int ** const p3 = &pa;    // must be initialized
    **p3 = 30;                // OK
    std::printf("  after **p3 = 30: a = %d\n", a);
    *p3 = pb;                 // OK: pa now points to b
    std::printf("  after *p3 = pb: *pa = %d\n", *pa);
    pa = &a;                  // restore pa

#ifdef ERR_P3_REBIND
    // Error: assignment of read-only variable 'p3'.
    p3 = &pb;
#endif

    // 5. const on all three levels
    std::printf("--- 5. const int * const * const p4: all three locked ---\n");
    cpa = &a;
    const int * const * const p4 = &cpa;
    std::printf("  **p4 = %d\n", **p4);

    // 6. int ** -> const int * const * is allowed, int ** -> const int ** is not
    std::printf("--- 6. adding const to int ** ---\n");
    pp = &pa;
    const int * const *safe = pp;    // OK: const is added on the middle level too
    std::printf("  const int * const *safe = pp: **safe = %d\n", **safe);

#ifdef ERR_ADD_CONST_BAD
    // Error: invalid conversion from 'int**' to 'const int**'.
    // If this were allowed, *bad = &some_const_int would make pa point to a const int,
    // and then *pa = 5 would modify a const object.
    const int **bad = pp;
#endif

    // 7. real use: a read-only array of strings
    std::printf("--- 7. const char * const *: read-only array of strings ---\n");
    const char *names[] = {"alice", "bob"};
    print_names(names, 2);

    return 0;
}
