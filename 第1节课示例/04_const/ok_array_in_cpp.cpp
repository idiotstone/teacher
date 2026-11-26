// ============================================================
// 课件 4.2：C++ 的 const 是真常量 —— 可以定义数组长度
//
// 编译运行：g++ ok_array_in_cpp.cpp -o ok_array.exe && ok_array.exe
// 对照：error_array_in_c.c（同样的代码在 C 里编译报错）
// ============================================================
#include <stdio.h>

const int a = 20;

int array[a];   // 合法！a 是编译期常量（编译阶段就替换成 20）

int main()
{
    printf("sizeof(array)/sizeof(int) = %d   (a = %d)\n",
           (int)(sizeof(array) / sizeof(int)), a);
    return 0;
}
