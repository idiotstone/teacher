// lesson20_format.cpp：对照课件 17 第 3—4 页格式化 IO 控制。
// 精度（setprecision/fixed/scientific）、对齐填充（setw/setfill/left/right）、
// 进制（dec/oct/hex/showbase），头文件 <iomanip> 必须引入。
// 记忆规则（课件第 4 页原话）：setw 只对下一个输出生效，其余格式符全局生效，
// 改了要手动恢复——本程序每段演示完都把状态改回去，这本身就是示范。
// 换行统一用 '\n'：本课要讲 endl 和 '\n' 的差别（刷新缓冲区的开销）。
#include <iostream>
#include <iomanip>

int main() {
    double pi = 3.1415926;

    std::cout << "-- 1. 精度 --\n";
    std::cout << std::setprecision(3) << pi << '\n';                 // 有效数字 3 位：3.14
    std::cout << std::fixed << std::setprecision(3) << pi << '\n';   // fixed：改成小数 3 位：3.142
    std::cout << std::scientific << pi << '\n';                      // 科学计数法：3.142e+00
    std::cout << std::defaultfloat << std::setprecision(6) << pi << '\n';  // 全部恢复默认：3.14159

    std::cout << "-- 2. 宽度、对齐与填充 --\n";
    std::cout << std::left << std::setfill('-');   // 左对齐 + 用 '-' 填充（都会一直生效）
    std::cout << std::setw(10) << "Name" << std::setw(6) << "Age" << '\n';
    std::cout << std::setw(10) << "Alice" << std::setw(6) << 18 << '\n';
    std::cout << std::setw(10) << "Bob" << std::setw(6) << 20 << '\n';
    std::cout << std::right << std::setfill(' ');  // 手动恢复默认，方便下一段对比
    std::cout << '[' << std::setw(8) << 255 << "] [" << 255 << "]\n";  // setw 只管下一个输出

    std::cout << "-- 3. 进制 --\n";
    int x = 255;
    std::cout << std::hex << std::showbase << x << '\n';   // 0xff：showbase 加进制前缀
    std::cout << std::oct << x << '\n';                    // 0377
    std::cout << std::dec << x << '\n';                    // 恢复十进制：255

    return 0;
}
