// ============================================================
// 课件 2.2 / 2.3：inline 内联函数 —— debug 与 release 的区别
//
// 误区：加了 inline 就一定内联吗？debug 版本也内联吗？
// 答案：inline 只是"建议"；debug(-O0) 要保留函数调用支持断点调试，
//       所以不展开；release(-O2) 才真正把函数体展开到调用处。
//
// 配套脚本：show_inline.bat
//   编译两次（-O0 和 -O2），各自反汇编，数一数有没有 "call sum"：
//     debug   (-O0)：能看到 call sum   → inline 没生效
//     release (-O2)：没有 call sum     → 函数体被直接展开
// ============================================================
#include <stdio.h>

inline int sum(int a, int b)
{
    return a + b;
}

int main()
{
    volatile int x = 10;          // volatile 防止编译器把变量也优化没
    volatile int y = 20;
    int z = sum(x, y);            // 编译后（release）直接展开为 x + y，函数调用消失
    printf("sum(x, y) = %d\n", z);
    return 0;
}
