// Build steps (normal version, links and runs):
//   g++ inline_odr_main.cpp inline_odr_a.cpp inline_odr_b.cpp -o inline_odr_demo
//   ./inline_odr_demo
//
// Error version (link error: multiple definition of twice):
//   g++ -DUSE_NO_INLINE inline_odr_main.cpp inline_odr_a.cpp inline_odr_b.cpp -o inline_odr_demo
#include <iostream>

int a_call(int x);
int b_call(int x);

int main()
{
    std::cout << "a_call(3) = " << a_call(3) << std::endl;
    std::cout << "b_call(4) = " << b_call(4) << std::endl;
    return 0;
}
