// Why const reference exists: no copy, no modification, and it accepts temporaries.
//
// Demo switches (pass -D on the command line, or uncomment the lines below):
//   ERR_MODIFY -> modify the object through a const reference, compile error
//   ERR_TEMP   -> bind a temporary to a non-const reference, compile error
// With both of them off, the program compiles and runs normally.
//
// Compile and run (normal version):
//   g++ const_reference.cpp -o const_reference
//   ./const_reference
//
// Trigger an error:
//   g++ -DERR_MODIFY const_reference.cpp -o const_reference
//   g++ -DERR_TEMP const_reference.cpp -o const_reference
//
// Expected output (normal version):
//   --- 1. pass by value ---
//     (Doc copied)
//     pages = 100
//   --- 2. pass by reference ---
//     pages = 100
//     after clear(): pages = 0
//   --- 3. pass by const reference ---
//     pages = 100
//   --- 4. const reference accepts a temporary ---
//     pages = 5
#include <cstdio>

// #define ERR_MODIFY
// #define ERR_TEMP

// A copy constructor that prints a message, so every copy is visible.
struct Doc {
    int pages;
    Doc(int p) : pages(p) {}
    Doc(const Doc &other) : pages(other.pages) { std::printf("  (Doc copied)\n"); }
};

// By value: the argument is copied into d.
void print_value(Doc d)
{
    std::printf("  pages = %d\n", d.pages);
}

// By reference: no copy, but the function is allowed to modify the caller's object.
void print_ref(Doc &d)
{
    std::printf("  pages = %d\n", d.pages);
}

void clear(Doc &d)
{
    d.pages = 0;
}

// By const reference: no copy, and the function can only read.
void print_const_ref(const Doc &d)
{
    std::printf("  pages = %d\n", d.pages);
}

#ifdef ERR_MODIFY
// Error: assignment of member 'Doc::pages' in read-only object.
void modify_const_ref(const Doc &d)
{
    d.pages = 0;
}
#endif

int main()
{
    // 1. pass by value: the copy constructor runs
    std::printf("--- 1. pass by value ---\n");
    Doc doc(100);
    print_value(doc);

    // 2. pass by reference: no copy, but the caller's object can be changed
    std::printf("--- 2. pass by reference ---\n");
    Doc doc2(100);
    print_ref(doc2);
    clear(doc2);
    std::printf("  after clear(): pages = %d\n", doc2.pages);

    // 3. pass by const reference: no copy, and the function cannot change the object
    std::printf("--- 3. pass by const reference ---\n");
    print_const_ref(doc);

    // 4. a const reference can bind to a temporary object
    std::printf("--- 4. const reference accepts a temporary ---\n");
    print_const_ref(Doc(5));

#ifdef ERR_TEMP
    // Error: cannot bind non-const lvalue reference of type 'Doc&' to an rvalue of type 'Doc'.
    print_ref(Doc(5));
#endif

    return 0;
}
