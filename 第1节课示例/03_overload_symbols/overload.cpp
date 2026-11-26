// ============================================================
// 课件 3.1 / 3.2：函数重载 —— 同名函数，各走各的版本
//
// 一组合法重载：函数名相同，参数列表不同（个数或类型）。
// 编译阶段，编译器根据你传的【实参类型】自动选择版本。
// 每个重载版本里打印一句话，运行结果直接显示"走了谁"。
//
// 注意：只有返回值不同【不构成】重载 —— 符号名里根本没记返回值。
//
// 这段代码放到 .c 文件里用 C 编译器编译会报"函数重定义"
// （见 error_overload_in_c.c）。
// ============================================================
#include <stdio.h>
#include <string.h>

bool compare(int a, int b)
{
    printf("  -> matched: compare(int, int)\n");
    return a > b;
}

bool compare(char a, char b)
{
    printf("  -> matched: compare(char, char)\n");
    return a > b;
}

bool compare(double a, double b)
{
    printf("  -> matched: compare(double, double)\n");
    return a > b;
}

bool compare(const char* a, const char* b)
{
    printf("  -> matched: compare(const char*, const char*)\n");
    return strcmp(a, b) > 0;
}

int main()
{
    printf("compare(10, 20):\n");          compare(10, 20);          // 都是 int
    printf("compare('a', 'b'):\n");        compare('a', 'b');        // 都是 char
    printf("compare(10.5, 20.5):\n");      compare(10.5, 20.5);      // 都是 double
    printf("compare(\"hello\", \"world\"):\n"); compare("hello", "world"); // 都是 const char*

    return 0;
}
