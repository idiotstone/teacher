/* ============================================================
 * C 版本的单个 compare —— 用来查看 C 编译器生成的函数符号。
 * 编译：gcc -c compare_c_one.c
 * 查看：nm compare_c_one.o   ->  符号就是函数名本身（compare）
 *
 * 在 64 位 Windows(MinGW-w64) 上 C 符号没有前导下划线；
 * 课件里 32 位环境（如 VC6/老 VS）的 C 符号是 _compare。
 * ============================================================ */
int compare(int a, int b)
{
    return a > b;
}
