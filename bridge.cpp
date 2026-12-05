// bridge.cpp：完整 C++17 程序
#include <iostream>
extern "C" int sum(int, int);
int main() { std::cout << sum(20, 30) << '\n'; }
