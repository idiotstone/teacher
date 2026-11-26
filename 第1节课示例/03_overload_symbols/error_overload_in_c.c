/* ============================================================
 * 预期编译【报错】的示例 —— 课件 3.1：C 语言不支持函数重载
 *
 * 同名函数写 4 个（参数类型不同），C++ 里是"重载"，C 里就是"重定义"。
 *
 * 编译：gcc -c error_overload_in_c.c
 * 预期错误：redefinition of 'compare'（每个都报）
 *
 * 原因：C 编译器生成函数符号只看函数名，
 *       4 个 compare 生成的符号全是 "compare"，必然冲突。
 * ============================================================ */
int compare(int a, int b)
{
    return a > b;
}

int compare(char a, char b)      /* C 编译器：又一个 compare？重定义！ */
{
    return a > b;
}

int compare(double a, double b)  /* 同上，继续报错 */
{
    return a > b;
}

int compare(const char* a, const char* b)
{
    return a[0] > b[0];
}
