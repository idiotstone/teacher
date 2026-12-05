#include <iostream>

void swap_ptr(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
void swap_ref(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}
int main() {
    int x = 10, y = 20;
    int& alias = x;
    std::cout << std::boolalpha << (&alias == &x) << '\n';
    swap_ptr(&x, &y);
    std::cout << x << ' ' << y << '\n';
    swap_ref(x, y);
    std::cout << x << ' ' << y << '\n';
}
