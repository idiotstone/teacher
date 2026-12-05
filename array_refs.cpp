#include <iostream>

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    int (*p)[5] = &arr;
    int (&q)[5] = arr;
    const int& lvalue_binding_to_temporary = 20;
    int&& rvalue_reference = 30;
    int* address = &arr[0];
    int*& pointer_alias = address;
    pointer_alias = &arr[1];
    std::cout << sizeof(arr) << ' ' << sizeof(p) << ' ' << sizeof(q) << '\n';
    std::cout << (*p)[0] << ' ' << q[4] << ' '
              << lvalue_binding_to_temporary << ' ' << rvalue_reference
              << ' ' << *address << '\n';
}
