// new and delete are operators (keywords), not functions.
// The new-expression does two things: call operator new (a function) to get raw memory,
// then call the constructor. The delete-expression does the reverse: destructor, then operator delete.
//
// Compile and run (default, compiles and runs):
//   g++ new_delete_operator.cpp -o new_delete_operator
//   ./new_delete_operator
//
// Treat new as a function / take its address (compile error):
//   g++ -DUSE_NEW_AS_FUNCTION new_delete_operator.cpp -o new_delete_operator
//
// Expected output (size is sizeof(Foo), 4 on typical platforms):
//   --- new expression ---
//   Foo::operator new, size=4
//   Foo::Foo
//   --- delete expression ---
//   Foo::~Foo
//   Foo::operator delete
//   --- call the function operator new directly ---
//   Foo::operator new, size=4
//   (no constructor was called)
//   Foo::operator delete
#include <cstddef>
#include <cstdio>
#include <cstdlib>

class Foo {
public:
    Foo() : v(0) { std::printf("Foo::Foo\n"); }
    ~Foo() { std::printf("Foo::~Foo\n"); }

    // The allocation function: this one IS a function, and it can be overloaded.
    static void *operator new(std::size_t size)
    {
        std::printf("Foo::operator new, size=%u\n", (unsigned)size);
        return std::malloc(size);
    }

    // The deallocation function.
    static void operator delete(void *p)
    {
        std::printf("Foo::operator delete\n");
        std::free(p);
    }

private:
    int v;
};

int main()
{
#ifdef USE_NEW_AS_FUNCTION
    // Error: new is a keyword, it has no address and cannot be used like a function name.
    auto addr = &new;
#endif

    std::printf("--- new expression ---\n");
    Foo *p = new Foo;      // operator new first, then the constructor

    std::printf("--- delete expression ---\n");
    delete p;              // destructor first, then operator delete

    std::printf("--- call the function operator new directly ---\n");
    void *raw = Foo::operator new(sizeof(Foo));   // only memory, no constructor
    std::printf("(no constructor was called)\n");
    Foo::operator delete(raw);

    return 0;
}
