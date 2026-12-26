// lesson21_header.h：对照课件 07 第 5—6 页"模板代码书写位置"的正确做法。
// 模板的定义（不只是声明）放进头文件：谁 #include 它，谁的翻译单元里就
// 同时有"模板的定义 + 模板的调用"，编译器看到调用才能实例化出代码。
// 特例化也跟着主模板放头文件；它已经不是模板，两个翻译单元会各得一份
// 定义，必须加 inline，否则链接时报 multiple definition。
#ifndef LESSON21_HEADER_H
#define LESSON21_HEADER_H

#include <cstring>

// 主模板：定义（函数体）就放在头文件里
template<typename T>
bool compare(T a, T b) {
    return a > b;
}

// const char* 特例化：非模板函数，头文件里定义要 inline
template<>
inline bool compare<const char*>(const char* a, const char* b) {
    return std::strcmp(a, b) > 0;
}

// 普通函数的老规矩：头文件只放声明，定义在 lesson21_other.cpp 里
void runOther();

#endif  // LESSON21_HEADER_H
