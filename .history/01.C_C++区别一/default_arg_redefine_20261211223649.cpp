// Compile: g++ default_arg_redefine.cpp -o default_arg_redefine
// Compile (error version): g++ -DUSE_REDEFINE default_arg_redefine.cpp -o default_arg_redefine
#include <iostream>

/*
 * Demo switch:
 *   - #define USE_REDEFINE enabled -> the default value is written again in the definition, compile error
 *   - comment out the line below   -> the default value is written only in the declaration, compiles and runs
 * You can also leave this line commented and pass -DUSE_REDEFINE on the command line.
 */
// #define USE_REDEFINE

// Declaration (usually in a header file): the default value is written here, once.
int add(int a, int b = 10);

#ifdef USE_REDEFINE

// Error: the default value of b is written again, even though it is the same value.
int add(int a, int b = 10)
{
    return a + b;
}

#else

// Definition: do not repeat the default value.
int add(int a, int b)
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
