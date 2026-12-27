// Two namespaces each define a function named print. No conflict.
//
// Compile and run:
//   g++ namespace_demo.cpp -o namespace_demo
//   ./namespace_demo
//
// Expected output:
//   A::print
//   B::print
#include <iostream>

namespace A {
void print()
{
    std::cout << "A::print" << std::endl;
}
void print1()
{
    std::cout << "A::print" << std::endl;
}
} // namespace A

namespace B {
void print()
{
    std::cout << "B::print" << std::endl;
}
} // namespace B

using A::print;
using namespace A;

int main()
{
    print();   // call print in namespace A
    print1();
    B::print();   // call print in namespace B
    return 0;
}
