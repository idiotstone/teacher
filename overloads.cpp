#include <cstring>
#include <iostream>

bool compare(int a, int b) { return a > b; }
bool compare(char a, char b) { return a > b; }
bool compare(double a, double b) { return a > b; }
bool compare(const char* a, const char* b) { return std::strcmp(a, b) > 0; }

int main() {
    std::cout << std::boolalpha
              << compare(10, 20) << ' ' << compare('b', 'a') << ' '
              << compare(10.5, 20.5) << ' '
              << compare("world", "hello") << '\n';
}
