// ============================================================
// 知识点 1.1 / 1.2：参数带默认值的函数（课件第 1~2 节）
// 编译运行：  g++ default_args.cpp -o default_args.exe && default_args.exe
// 注意：这段代码如果放进 .c 文件用 C 编译器编译，直接报错！
//       （见同目录 error_01_default_in_c.c）
// ============================================================
#include <stdio.h>

// 两个参数都给默认值（课件 1.2）
int sum(int a = 10, int b = 20)
{
    return a + b;
}

int main()
{
    printf("sum(30, 40) = %d   // 30->a, 40->b (defaults unused)\n", sum(30, 40));
    printf("sum(50)     = %d   // 50->a, b uses default 20\n",       sum(50));
    printf("sum()       = %d   // a uses default 10, b uses default 20\n", sum());

    // sum(, 60);   // 错误！！！ 实参不能把左边的空出来，必须从左向右依次给出
    //              // （取消注释后编译报错：expected expression）

    return 0;
}
