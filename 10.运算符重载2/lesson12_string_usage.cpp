// lesson12_string_usage.cpp：对照课件 10 第 1—2 页（std::string 常用方法）。
// 构造、拷贝构造、赋值、operator+、operator[]、比较、find、substr、
// length、empty、c_str、operator>>——string 的这些能力全是运算符重载 + 成员方法。
// 程序含 cin，自动验证时用管道喂数据（交互上课时改为手输）：
//   printf 'CppRocks\n' | ./lesson12_string_usage.exe
#include <iostream>
#include <string>

int main() {
    std::cout << std::boolalpha;

    // 构造与输出
    std::string s1("Hello");
    std::string s2("World");
    std::string s3;                        // 空字符串
    std::cout << "s1: " << s1 << '\n';
    std::cout << "s2: " << s2 << '\n';
    std::cout << "s3: \"" << s3 << "\"\n";

    // 拷贝构造
    std::string s4(s1);
    std::cout << "s4 (copy of s1): " << s4 << '\n';

    // 赋值
    s3 = s2;
    std::cout << "s3 (assigned s2): " << s3 << '\n';

    // operator+
    std::string s5 = s1 + s2;
    std::cout << "s1 + s2: " << s5 << '\n';

    // operator[]：可读可写
    std::cout << "s1[0]: " << s1[0] << '\n';
    s1[0] = 'h';
    std::cout << "after s1[0] = 'h': " << s1 << '\n';

    // 比较：内置 char* 比的是地址，string 比的是内容
    std::string s6("Hello");
    std::string s7("Hello");
    std::string s8("World");
    std::cout << "s6 == s7: " << (s6 == s7) << '\n';
    std::cout << "s6 != s8: " << (s6 != s8) << '\n';

    // find：找到返回起始下标，找不到返回 npos
    std::string s9("Hello World");
    std::cout << "find \"World\" in s9: " << s9.find("World") << '\n';
    std::cout << "find \"abc\" in s9: " << s9.find("abc") << '\n';
    std::cout << "s9.find(\"abc\") == std::string::npos: "
              << (s9.find("abc") == std::string::npos) << '\n';

    // substr：substr(pos, len) 截取 [pos, pos+len)
    std::string s10("Programming");
    std::string sub1 = s10.substr(0, 4);
    std::string sub2 = s10.substr(4);      // 只给一个参数：截到末尾
    std::cout << "substr(0, 4): " << sub1 << '\n';
    std::cout << "substr(4): " << sub2 << '\n';

    // length / empty
    std::cout << "s10 length: " << s10.length() << '\n';
    std::cout << "s3 empty: " << s3.empty() << '\n';
    std::cout << "s3 length: " << s3.length() << '\n';

    // c_str：拿 const char* 给 C 接口用
    const char* cstr = s10.c_str();
    std::cout << "c_str(): " << cstr << '\n';

    // 输入：>> 遇空白符（空格/回车）停
    std::cout << "input a string: ";
    std::string s11;
    std::cin >> s11;
    std::cout << "you typed: " << s11 << '\n';
    return 0;
}
