/* ============================================================
 * 兼容头文件示例 —— C 语言使用者
 * 编译链接：gcc use_c.c mylib.o -o use_c.exe
 * 宏 __cplusplus 不存在 -> 头文件里 extern "C" 部分被跳过
 * ============================================================ */
#include <stdio.h>
#include "mylib.h"

int main()
{
    showMsg("hello from a C file (.c)");
    printf("add(3, 4) = %d\n", add(3, 4));
    return 0;
}
