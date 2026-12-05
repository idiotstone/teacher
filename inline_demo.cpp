#include <iostream>

inline int sum(int a, int b) { return a + b; }

int main() {
    int x = 10, y = 20;
    std::cout << sum(x, y) << '\n';
}
