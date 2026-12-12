// Compile: g++ default_arg_twice.cpp -o default_arg_twice
// Expected: compile error. The default value of b is specified twice in the same scope.
#include <iostream>

int sum(int a, int b = 20);
int sum(int a, int b = 21);   // Error: the default value of b is given again, even with the same value.

int sum(int a, int b)
{
    return a + b;
}

int main()
{
    std::cout << sum(1) << std::endl;
    return 0;
}
