// lesson21_other.cpp：翻译单元 2。同样 #include 头文件，同样实例化
// compare<int>：两个 .cpp 各自生成一份同名模板函数，链接器把它们当
// 重复的弱符号合并成一份，所以能链接成功——模板放头文件的效果。
#include <iostream>
#include "lesson21_header.h"

void runOther() {
    std::cout << "-- from lesson21_other.cpp --" << '\n';
    std::cout << "compare<int>(20, 10) = " << compare<int>(20, 10) << '\n';
    std::cout << "compare(\"world\", \"hello\") = " << compare("world", "hello") << '\n';
}
