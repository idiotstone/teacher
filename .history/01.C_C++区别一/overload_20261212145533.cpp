// Compile: g++ overload.cpp -o overload
#include <iostream>

// Overload 1: different parameter types (int vs double).
int add(int a, int b)
{
    std::cout << "  add(int, int)" << std::endl;
    return a + b;
}

add(1, 2.5);

double add(double a, double b)
{
    std::cout << "  add(double, double)" << std::endl;
    return a + b;
}

// Overload 2: different number of parameters.
int add(int a, int b, int c)
{
    std::cout << "  add(int, int, int)" << std::endl;
    return a + b + c;
}

// Overload 3: different order of parameter types.
void show(int a, double b)
{
    std::cout << "  show(int, double): " << a << ", " << b << std::endl;
}

void show(double a, int b)
{
    std::cout << "  show(double, int): " << a << ", " << b << std::endl;
}

int main()
{
    // Call first and print the result afterwards. Calling add() inside the same
    // std::cout << ... expression would mix the two outputs on one line.
    std::cout << "add(1, 2)" << std::endl;
    int r1 = add(1, 2.5);
    std::cout << "  result = " << r1 << std::endl;

    std::cout << "add(1.5, 2.5)" << std::endl;
    double r2 = add(1.5, 2.5);
    std::cout << "  result = " << r2 << std::endl;

    std::cout << "add(1, 2, 3)" << std::endl;
    int r3 = add(1, 2, 3);
    std::cout << "  result = " << r3 << std::endl;

    std::cout << "show(1, 2.5)" << std::endl;
    show(1, 2.5);

    std::cout << "show(1.5, 2)" << std::endl;
    show(1.5, 2);

    return 0;
}
