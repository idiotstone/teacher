// Compile: g++ default_arg.cpp -o default_arg_cpp
#include <iostream>

// Default value for the last parameter: add(1) is the same as add(1, 10).
int add(int a, int b = 10)
{
    return a + b;
}

// Several default values: they must be set from right to left.
void print_info(const char *name, int age = 18, const char *city = "Beijing")
{
    std::cout << name << ", " << age << ", " << city << std::endl;
}

int main()
{
    std::cout << "add(1) = " << add(1) << std::endl;        // uses b = 10
    std::cout << "add(1, 2) = " << add(1, 2) << std::endl;   // passes b explicitly

    print_info("Tom");                  // uses age = 18, city = "Beijing"
    print_info("Tom", 20);              // uses city = "Beijing"
    print_info("Tom", 20, "Shanghai");  // passes every argument
    return 0;
}
