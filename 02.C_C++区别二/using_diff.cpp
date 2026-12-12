// Difference between a using-declaration and a using-directive.
// A and B both define x.
//
// Default (using-directive, compiles and runs, prints "1 2"):
//   g++ using_diff.cpp -o using_diff
//
// Using x without a prefix (compile error: reference to 'x' is ambiguous):
//   g++ -DUSE_AMBIGUOUS_USE using_diff.cpp -o using_diff
//
// Using-declaration (compile error at the second using line, x conflicts):
//   g++ -DUSE_DECLARATION using_diff.cpp -o using_diff
#include <iostream>

namespace A {
int x = 1;
} // namespace A

namespace B {
int x = 2;
} // namespace B

#ifdef USE_DECLARATION

// using-declaration: each line introduces the name x right here.
// The second line conflicts with the first one, so the error is reported on this line.
using A::x;
using B::x;

#else

// using-directive: only makes the names of A and B visible to lookup.
// Having both lines is fine; an error appears only when x is used without a prefix.
using namespace A;
using namespace B;

#endif

int main()
{
#ifndef USE_DECLARATION
    // With the prefix there is no ambiguity.
    std::cout << A::x << " " << B::x << std::endl;
#endif

#ifdef USE_AMBIGUOUS_USE
    // Error: x could be A::x or B::x.
    std::cout << x << std::endl;
#endif
    return 0;
}
