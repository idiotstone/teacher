// Compile: g++ default_arg_right.cpp -o default_arg_right
// Compile (error version): g++ -DUSE_LEFT_DEFAULT default_arg_right.cpp -o default_arg_right
#include <iostream>

/*
 * Demo switch:
 *   - #define USE_LEFT_DEFAULT enabled -> default value on the left parameter, compile error
 *   - comment out the line below        -> default value on the right parameter, compiles and runs
 * You can also leave this line commented and pass -DUSE_LEFT_DEFAULT on the command line.
 */
// #define USE_LEFT_DEFAULT

#ifdef USE_LEFT_DEFAULT

// Error: a has a default value, but b on its right does not.
int add(int a = 1, int b)
{
    return a + b;
}

#else

// Right: default values start from the rightmost parameter.
int add(int a, int b = 10)
{
    return a + b;
}

#endif

int main()
{
    std::cout << "add(1) = " << add(1) << std::endl;        // uses b = 10
    std::cout << "add(1, 2) = " << add(1, 2) << std::endl;   // passes b explicitly
    return 0;
}
