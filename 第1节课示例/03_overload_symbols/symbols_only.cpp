// ============================================================
// 课件 3.2：函数重载的原理 —— 函数符号（名字修饰 name mangling）
//
// 本文件只有 4 个重载函数，专门用来编译成 .o 后用 nm 查看符号：
//   C   编译器：符号只由【函数名】决定     -> compare
//                4 个同名函数 => 符号冲突 => C 不支持重载
//   C++ 编译器：符号由【函数名+参数列表】构成（GCC 修饰规则）
//                _Z7compareii   (int, int)
//                _Z7comparecc   (char, char)
//                _Z7comparedd   (double, double)
//                _Z7comparePKcS0_ (const char*, const char*)
//                4 个不同的符号，各回各家，互不打架。
//
// 课件上写的 compare_int_int 是"概念符号"，帮助理解；
// 真实编译器用的是名字修饰，配套脚本 show_symbols.bat 会同时展示
// GCC 风格和 MSVC 风格（用 clang++ 按 MSVC ABI 编译）两种真实符号。
//
// 注：函数体故意写得极简（不用任何头文件），方便两种编译器对比。
// ============================================================
bool compare(int a, int b)
{
    return a > b;
}

bool compare(char a, char b)
{
    return a > b;
}

bool compare(double a, double b)
{
    return a > b;
}

bool compare(const char* a, const char* b)
{
    return a[0] > b[0];   // 只为演示符号，不纠结实现
}
