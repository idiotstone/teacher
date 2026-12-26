// Compile: g++ default_arg_position.cpp -o default_arg_position
#include <iostream>

// Two default values: a = 1, b = 10.
// Arguments are matched from left to right, so the first argument always goes to a.
int add(int a = 1, int b = 10)
{
    std::cout << "  a = " << a << ", b = " << b << std::endl;
    return a + b;
}

int main()
{
    int r;

    std::cout << "add()          -> no argument, both defaults used" << std::endl;
    r = add();
    std::cout << "  result = " << r << std::endl;   // 1 + 10 = 11

    std::cout << "add(5)         -> 5 goes to a, b uses default" << std::endl;
    r = add(5);
    std::cout << "  result = " << r << std::endl;   // 5 + 10 = 15

    std::cout << "add(5, 20)     -> 5 goes to a, 20 goes to b" << std::endl;
    r = add(5, 20);
    std::cout << "  result = " << r << std::endl;   // 5 + 20 = 25

    // Not allowed: you cannot skip a to pass only b.
    // add(, 20);   // compile error: expected primary-expression before ',' token
    // To set b you must also pass a: add(1, 20).
    std::cout << "add(1, 20)     -> to change only b, a must be passed too" << std::endl;
    r = add(1, 20);
    std::cout << "  result = " << r << std::endl;   // 1 + 20 = 21

    return 0;
}
