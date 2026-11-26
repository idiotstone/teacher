// ============================================================
// 课件 3.3 extern "C" —— 【错误】用法（预期链接报错）
//
// C 写的 sum 编译成库后符号是 "sum"；
// 本文件用 C++ 编译器编译，链接时它去找的是 C++ 修饰规则生成的
// 符号 "_Z3sumii"（相当于课件说的 sum_int_int）——
// 拿着 A 家的钥匙去开 B 家的门，当然打不开！
//
// 链接命令：g++ main_broken.cpp sumlib.dll -o broken.exe
// 预期报错：undefined reference to `sum(int, int)'
//           （详细信息里能看到它在找 _Z3sumii）
//
// 修复方法见 main_fixed.cpp：把声明括进 extern "C" { } 里。
// ============================================================
#include <stdio.h>

int sum(int, int);   // 普通声明：C++ 按"自己人"的规则去找符号 -> 找不到

int main()
{
    printf("sum(20, 30) = %d\n", sum(20, 30));
    return 0;
}
