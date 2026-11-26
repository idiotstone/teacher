/* ============================================================
 * 兼容头文件示例 —— 库的实现（C 语言）
 * 编译：gcc -c mylib.c   ->  符号按 C 规则生成：showMsg / add
 * ============================================================ */
#include <stdio.h>
#include "mylib.h"

void showMsg(const char* msg)
{
    printf("[mylib] %s\n", msg);
}

int add(int a, int b)
{
    return a + b;
}
