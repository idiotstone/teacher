// Compile: g++ overload_return_only.cpp -o overload_return_only
// Expected: compile error. Functions that differ only in the return type cannot be overloaded.
#include <iostream>

int f(int a)
{
    return a;
}

// Error: same name and same parameter list as above, only the return type differs.
double f(int a)
{
    return a + 0.5;
}

int main()
{
    // Which f should be called? The compiler only looks at the arguments, not at the return type.
    std::cout << f(1) << std::endl;
    return 0;
}
