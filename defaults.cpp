#include <iostream>

int sum(int a, int b = 20);
int sum(int a, int b) { return a + b; }

int main() {
    std::cout << sum(10) << ' ' << sum(20, 30) << '\n';
    std::cout << sum() << '\n'; // 此行仅演示诊断：sum() 缺少 a，见下方修正说明
}
