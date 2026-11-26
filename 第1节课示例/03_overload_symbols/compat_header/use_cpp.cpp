// ============================================================
// 兼容头文件示例 —— C++ 语言使用者
// 编译链接：g++ use_cpp.cpp mylib.o -o use_cpp.exe
// 宏 __cplusplus 存在 -> 头文件自动放开 extern "C"，
// 于是 g++ 按 C 符号规则去找 showMsg/add，和 mylib.o 里的符号对上了。
//
// 如果把 mylib.h 里的 #ifdef __cplusplus 保护去掉，
// 这个文件立刻链接报错（和 extern_c/main_broken.cpp 同款错误）。
// ============================================================
#include <stdio.h>
#include "mylib.h"

int main()
{
    showMsg("hello from a C++ file (.cpp)");
    printf("add(3, 4) = %d\n", add(3, 4));
    return 0;
}
