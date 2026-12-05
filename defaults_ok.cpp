// defaults_ok.cpp
#include <iostream>

int sum(int a, int b = 20);
int sum(int a, int b) { return a + b; }

int main() {
    std::cout << sum(10) << ' ' << sum(20, 30) << '\n';
    std::cout << sum(5) << '\n';
}
