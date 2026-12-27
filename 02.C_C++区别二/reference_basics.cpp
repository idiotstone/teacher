// What is a reference: an alias for an existing object.
//
// Compile and run:
//   g++ reference_basics.cpp -o reference_basics
//   ./reference_basics
//
// Expected output:
//   --- 1. a reference is an alias ---
//   a = 20, r = 20
//   same address: yes
//   --- 2. pass by reference ---
//   before swap: x = 1, y = 2
//   after swap: x = 2, y = 1
//   --- 3. const reference ---
//   len = 5
#include <cstdio>
#include <string>

// Both parameters are aliases of the caller's variables, so no pointers are needed.
void swap_ref(int &p, int &q)
{
    int t = p;
    p = q;
    q = t;
}

// const reference: no copy of the string, and the function cannot modify it.
void print_len(const std::string &s)
{
    std::printf("len = %d\n", static_cast<int>(s.size()));
}

int main()
{
    // 1. a reference is another name of the same object
    std::printf("--- 1. a reference is an alias ---\n");
    int a = 10;
    int b = 50;
    int &r = a;            // must be initialized when declared
    r = b;                // same as a = 20
    a = b;
    std::printf("a = %d, r = %d, b = %d\n", a, r, b);
    std::printf("same address: %s\n", &r == &a ? "yes" : "no");

    // 2. pass by reference: the function changes the caller's variables
    std::printf("--- 2. pass by reference ---\n");
    int x = 1, y = 2;
    std::printf("before swap: x = %d, y = %d\n", x, y);
    swap_ref(x, y);
    std::printf("after swap: x = %d, y = %d\n", x, y);

    // 3. const reference: read-only access without copying
    std::printf("--- 3. const reference ---\n");
    std::string text = "hello";
    print_len(text);

    return 0;
}
