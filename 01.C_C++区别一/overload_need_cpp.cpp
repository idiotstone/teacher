// Compile: g++ overload_need_cpp.cpp -o overload_need_cpp
#include <iostream>

/*
 * C++ has function overloading: the same name can be used for different parameter lists.
 * The caller always writes add(...) and the compiler picks the right version from the arguments.
 */
int add(int a, int b)
{
    return a + b;
}

long add(long a, long b)
{
    return a + b;
}

double add(double a, double b)
{
    return a + b;
}

// Different number of parameters: still the same name.
int add(int a, int b, int c)
{
    return a + b + c;
}

int main()
{
    std::cout << "add(1, 2) = " << add(1, 2) << std::endl;
    std::cout << "add(100000L, 200000L) = " << add(100000L, 200000L) << std::endl;
    std::cout << "add(1.5, 2.5) = " << add(1.5, 2.5) << std::endl;
    std::cout << "add(1, 2, 3) = " << add(1, 2, 3) << std::endl;

    // The double version is chosen automatically, so 1.5 and 2.5 are not truncated.
    return 0;
}
