// lesson21_main.cpp：翻译单元 1。包含头文件后直接使用模板，
// 本文件内就能看到模板定义 + 调用点，编译器据此实例化 compare<int>/<double>。
// 和 lesson21_template.cpp 各有 main，不要一起编译。
#include <iostream>
#include "lesson21_header.h"

int main() {
    std::cout << std::boolalpha;
    std::cout << "-- from lesson21_main.cpp --" << '\n';
    std::cout << "compare<int>(10, 20) = " << compare<int>(10, 20) << '\n';
    std::cout << "compare(3.5, 2.5)    = " << compare(3.5, 2.5) << '\n';
    std::cout << "compare(\"abc\", \"abd\") = " << compare("abc", "abd") << '\n';
    runOther();   // 调另一个 .cpp 里定义的普通函数，它内部也在用模板
    return 0;
}
