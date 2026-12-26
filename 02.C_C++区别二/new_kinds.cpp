// Kinds of new: plain new, nothrow new, placement new, and const new.
//
// Compile and run:
//   g++ new_kinds.cpp -o new_kinds
//   ./new_kinds
//
// Expected output:
//   --- 1. plain new ---
//   Foo(1)
//   ~Foo
//   caught std::bad_alloc
//   --- 2. nothrow new ---
//   returned nullptr
//   --- 3. placement new ---
//   Foo(7)
//   same address: yes
//   ~Foo
//   --- 4. const new ---
//   Foo(9)
//   ~Foo
//   *ci = 10
#include <cstddef>
#include <cstdio>
#include <new>

class Foo {
public:
    Foo(int n = 0) : v(n) { std::printf("Foo(%d)\n", v); }
    ~Foo() { std::printf("~Foo\n"); }

private:
    int v;
};

int main()
{
    // A size that no machine can satisfy. volatile keeps the compiler from folding it.
    volatile std::size_t huge = static_cast<std::size_t>(-1);

    // 1. plain new: failure throws std::bad_alloc
    std::printf("--- 1. plain new ---\n");
    Foo *p = new Foo(1);
    delete p;
    try {
        char *big = new char[huge];
        big[0] = 0;
        delete[] big;
        std::printf("allocation ok\n");
    } catch (const std::bad_alloc &) {
        std::printf("caught std::bad_alloc\n");
    }

    // 2. nothrow new: failure returns nullptr, nothing is thrown
    std::printf("--- 2. nothrow new ---\n");
    char *q = new (std::nothrow) char[huge];
    if (q == nullptr) {
        std::printf("returned nullptr\n");
    } else {
        std::printf("allocation ok\n");
        delete[] q;
    }

    // 3. placement new: no allocation, only constructs an object in memory you supply
    std::printf("--- 3. placement new ---\n");
    alignas(Foo) unsigned char buf[sizeof(Foo)];   // memory on the stack
    Foo *r = new (buf) Foo(7);
    std::printf("same address: %s\n",
                static_cast<void *>(r) == static_cast<void *>(buf) ? "yes" : "no");
    r->~Foo();             // call the destructor explicitly, never delete r

    // 4. const new: creates a constant object, the pointer type is const T *
    std::printf("--- 4. const new ---\n");
    const Foo *c = new const Foo(9);
    delete c;                            // deleting a pointer-to-const is allowed
    const int *ci = new const int(10);   // a const object must be initialized
    std::printf("*ci = %d\n", *ci);
    delete ci;

    return 0;
}
