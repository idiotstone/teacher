// Reference vs pointer: what they share and where they differ.
//
// Compile and run:
//   g++ reference_vs_pointer.cpp -o reference_vs_pointer
//   ./reference_vs_pointer
//
// Expected output:
//   --- 1. both can modify the original ---
//     after *p = 20: a = 20
//     after r = 30: a = 30
//   --- 2. address ---
//     p == &a: yes
//     &r == &a: yes
//     &p == &a: no
//   --- 3. rebinding ---
//     after p = &b: *p = 2
//     after r = b: a = 2, r = 2
//   --- 4. null ---
//     np is null, do not dereference it
//   --- 5. function parameter ---
//     after swap_ptr(&x, &y): x = 2, y = 1
//     after swap_ref(x, y): x = 1, y = 2
#include <cstdio>

// Pointer version: the caller passes addresses, the function dereferences them.
void swap_ptr(int *pa, int *pb)
{
    int t = *pa;
    *pa = *pb;
    *pb = t;
}

// Reference version: the caller passes the variables, the function uses the names.
void swap_ref(int &ra, int &rb)
{
    int t = ra;
    ra = rb;
    rb = t;
}

int main()
{
    int a = 1;
    int b = 2;
    int *p = &a;    // a pointer holds the address of a
    int &r = a;     // a reference is another name of a

    // 1. both can modify the original object
    std::printf("--- 1. both can modify the original ---\n");
    *p = 20;                 // pointer: dereference first
    std::printf("  after *p = 20: a = %d\n", a);
    r = 30;                  // reference: use the name directly
    std::printf("  after r = 30: a = %d\n", a);

    // 2. address: &r is the address of a, &p is the address of the pointer itself
    std::printf("--- 2. address ---\n");
    std::printf("  p == &a: %s\n", (p == &a) ? "yes" : "no");
    std::printf("  &r == &a: %s\n", (&r == &a) ? "yes" : "no");
    // (void *) is only used to compare addresses of different types
    std::printf("  &p == &a: %s\n", ((void *)&p == (void *)&a) ? "yes" : "no");

    // 3. rebinding: a pointer can point elsewhere, a reference cannot
    std::printf("--- 3. rebinding ---\n");
    p = &b;                  // p now points to b
    std::printf("  after p = &b: *p = %d\n", *p);
    r = b;                   // not rebinding: assigns the value of b to a
    std::printf("  after r = b: a = %d, r = %d\n", a, r);

    // 4. null: a pointer can be null, a reference cannot
    std::printf("--- 4. null ---\n");
    int *np = nullptr;
    if (np == nullptr) {
        std::printf("  np is null, do not dereference it\n");
    }

    // 5. function parameter: same result, different call style
    std::printf("--- 5. function parameter ---\n");
    int x = 1;
    int y = 2;
    swap_ptr(&x, &y);
    std::printf("  after swap_ptr(&x, &y): x = %d, y = %d\n", x, y);
    swap_ref(x, y);
    std::printf("  after swap_ref(x, y): x = %d, y = %d\n", x, y);

    return 0;
}
