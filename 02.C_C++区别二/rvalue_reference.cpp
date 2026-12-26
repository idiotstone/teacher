// Lvalue reference vs rvalue reference.
//
// Demo switches (pass -D on the command line, or uncomment the lines below):
//   ERR_LVALUE_REF_TEMP -> bind a non-const lvalue reference to a temporary, compile error
//   ERR_RVALUE_REF_VAR  -> bind an rvalue reference to a named variable, compile error
// With both of them off, the program compiles and runs normally.
//
// Compile and run (normal version):
//   g++ rvalue_reference.cpp -o rvalue_reference
//   ./rvalue_reference
//
// Trigger an error:
//   g++ -DERR_LVALUE_REF_TEMP rvalue_reference.cpp -o rvalue_reference
//   g++ -DERR_RVALUE_REF_VAR rvalue_reference.cpp -o rvalue_reference
//
// Expected output (normal version):
//   --- 1. lvalue reference ---
//     a = 10, r = 10
//     after r = 20: a = 20
//   --- 2. rvalue reference ---
//     rr = 10
//     after rr = 20: rr = 20
//   --- 3. overload resolution ---
//     lvalue overload: 1
//     rvalue overload: 10
//   --- 4. why rvalue references exist ---
//     Item(1): copied
//     Item(1): moved
#include <cstdio>
#include <utility>   // std::move

// #define ERR_LVALUE_REF_TEMP
// #define ERR_RVALUE_REF_VAR

// Accepts lvalues only (named objects).
void show(int &x)
{
    std::printf("  lvalue overload: %d\n", x);
}

// Accepts rvalues only (temporaries).
void show(int &&x)
{
    std::printf("  rvalue overload: %d\n", x);
}

// A tiny class that reports how it is created from another Item.
struct Item {
    int id;
    Item(int i) : id(i) {}

    // The source is an lvalue: it is still needed, so make a copy.
    Item(const Item &other) : id(other.id) { std::printf("  Item(%d): copied\n", id); }

    // The source is an rvalue: it is about to be destroyed, so take it over.
    // A real class would take over a pointer here instead of copying the data.
    Item(Item &&other) : id(other.id) { std::printf("  Item(%d): moved\n", id); }
};

int main()
{
    // 1. lvalue reference: an alias of a named variable
    std::printf("--- 1. lvalue reference ---\n");
    int a = 10;
    int &r = a;
    std::printf("  a = %d, r = %d\n", a, r);
    r = 20;
    std::printf("  after r = 20: a = %d\n", a);

#ifdef ERR_LVALUE_REF_TEMP
    // Error: a non-const lvalue reference cannot bind to the temporary 10.
    int &bad = 10;
#endif

    // 2. rvalue reference: binds to a temporary and keeps it alive
    std::printf("--- 2. rvalue reference ---\n");
    int &&rr = 10;
    std::printf("  rr = %d\n", rr);
    rr = 20;                 // the temporary can be modified through rr
    std::printf("  after rr = 20: rr = %d\n", rr);

#ifdef ERR_RVALUE_REF_VAR
    // Error: an rvalue reference cannot bind to the named variable a.
    int &&bad2 = a;
#endif

    // 3. overload resolution: the compiler picks by value category
    std::printf("--- 3. overload resolution ---\n");
    int b = 1;
    show(b);                 // b has a name: lvalue
    show(10);                // 10 is a temporary: rvalue

    // 4. why rvalue references exist: copy what is still needed, take over what is about to die
    std::printf("--- 4. why rvalue references exist ---\n");
    Item x(1);
    Item c(x);               // x is still needed: copy constructor
    Item m(std::move(x));    // x is declared no longer needed: move constructor

    return 0;
}
