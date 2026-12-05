#include <iostream>

int main() {
    int a = 10, b = 20;
    int* p = &a;
    const int* read_only = p;
    int* const fixed_pointer = &a;
    int** double_pointer = &p;
    int* const* view_of_pointer = double_pointer;
    a = 11;
    *fixed_pointer = 12;
    p = &b;
    std::cout << a << ' ' << *read_only << ' ' << *p << ' '
              << **view_of_pointer << '\n';
}
