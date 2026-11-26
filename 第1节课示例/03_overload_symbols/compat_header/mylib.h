/* ============================================================
 * 课件 3.4 __cplusplus —— C/C++ 通用的兼容头文件（标准套路）
 *
 * __cplusplus 是 C++ 编译器才定义的宏（"C++ 编译器的身份证"）：
 *   - 用 C++ 编译时：宏存在 -> 放开 extern "C"，按 C 符号规则链接
 *   - 用 C   编译时：宏不存在 -> extern "C" 不会出现，C 也不认识它
 * 这样同一个头文件，.c 和 .cpp 都能 include，都能链接通过。
 * 以后看开源库的头文件，全是这个套路。
 * ============================================================ */
#ifndef MYLIB_H
#define MYLIB_H

#ifdef __cplusplus
extern "C" {          /* C++ 编译时，按 C 的链接规则处理下面的声明 */
#endif

/* 函数声明（C/C++ 通用）：库由 C 语言实现（见 mylib.c） */
void showMsg(const char* msg);
int  add(int a, int b);

#ifdef __cplusplus
}                    /* 结束 extern "C" */
#endif

#endif /* MYLIB_H */
