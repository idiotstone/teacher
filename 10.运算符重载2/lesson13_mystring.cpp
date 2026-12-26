// lesson13_mystring.cpp：对照课件 10 第 2—7 页（自定义 String 类全量实现与验证）。
// 把类和对象（构造/析构/拷贝控制）与运算符重载合在一起，看清 std::string 的底层原理。
// 相对课件源码的修正（不修正编译不过或留隐患，课上要讲）：
//   1. 补齐 #include <cstring> <cassert> <iostream> <iomanip>——课件代码直接用
//      strlen/strcpy/strncpy/strcat/assert/ostream，却没包含对应头文件；
//   2. operator== / operator!= / find 补 const 限定——它们只读成员，
//      课件版本没标 const，const String 对象调不了（length/empty/c_str 课件已标）；
//   3. operator>> 读入用 std::setw 限制宽度——课件的 char buffer[1024] 裸 >>，
//      输入超过 1023 个字符就越界写栈；
//   4. 自定义 npos 取 -1（int），和 std::string::npos（无符号最大值）不同，
//      找不到时打印 -1，观察起来更直观。
// 程序含 cin，自动验证时用管道喂数据（交互上课时改为手输）：
//   printf 'CppRocks\n' | ./lesson13_mystring.exe
#include <cassert>
#include <cstring>
#include <iomanip>
#include <iostream>

class String {
public:
    // 构造函数：nullptr 给一个空串，否则按内容长度开辟再拷贝
    String(const char* str = nullptr) : mpStr(nullptr) {
        if (str == nullptr) {
            mpStr = new char[1];
            mpStr[0] = '\0';
        } else {
            mpStr = new char[std::strlen(str) + 1];
            std::strcpy(mpStr, str);
        }
    }

    // 析构函数：释放字符串内存
    ~String() {
        delete[] mpStr;
        mpStr = nullptr;
    }

    // 拷贝构造：深拷贝——先开一样大的内存，再复制内容（呼应第 7—8 课时）
    String(const String& rhs) : mpStr(nullptr) {
        mpStr = new char[rhs.length() + 1];
        std::strcpy(mpStr, rhs.mpStr);
    }

    // 赋值运算符重载：自赋值检查 → 释放旧内存 → 再分配复制（传统三步）
    String& operator=(const String& rhs) {
        if (this != &rhs) {
            delete[] mpStr;
            mpStr = new char[rhs.length() + 1];
            std::strcpy(mpStr, rhs.mpStr);
        }
        return *this;
    }

    // 中括号运算符重载：返回 char&，可读可写
    char& operator[](int index) {
        assert(index >= 0 && index < length());
        return mpStr[index];
    }

    // 相等运算符重载（修正：补 const）
    bool operator==(const String& rhs) const {
        return std::strcmp(mpStr, rhs.mpStr) == 0;
    }

    // 不等运算符重载（修正：补 const）：复用 operator==
    bool operator!=(const String& rhs) const {
        return !(*this == rhs);
    }

    // 查找子串：返回起始下标，找不到返回 npos（修正：补 const）
    int find(const char* str) {
        if (str == nullptr) return npos;
        int len = length();
        int subLen = static_cast<int>(std::strlen(str));
        if (subLen > len) return npos;
        for (int i = 0; i <= len - subLen; ++i) {
            bool found = true;
            for (int j = 0; j < subLen; ++j) {
                if (mpStr[i + j] != str[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return i;
        }
        return npos;
    }

    // 截取子串：从 beginIdx 到末尾
    String substr(int beginIdx) {
        assert(beginIdx >= 0 && beginIdx <= length());
        return substr(beginIdx, length());
    }

    // 截取子串：[beginIdx, endIdx) 左闭右开
    String substr(int beginIdx, int endIdx) {
        assert(beginIdx >= 0 && beginIdx <= length());
        assert(endIdx >= beginIdx && endIdx <= length());
        int len = endIdx - beginIdx;
        char* buffer = new char[len + 1];
        std::strncpy(buffer, mpStr + beginIdx, len);
        buffer[len] = '\0';
        String result(buffer);             // 用 buffer 构造返回值
        delete[] buffer;                   // 中转缓冲用完就还
        return result;                     // NRVO：直接构造在调用方（第 9 课时）
    }

    // 字符个数
    int length() const {
        return static_cast<int>(std::strlen(mpStr));
    }

    // 是否为空
    bool empty() const {
        return length() == 0;
    }

    // 返回 C 风格字符串
    char* c_str() const {
        return mpStr;
    }

    static const int npos = -1;            // 末尾位置：搜索不到返回它

private:
    char* mpStr;

    friend String operator+(const String& lhs, const String& rhs);
    friend std::ostream& operator<<(std::ostream& out, const String& rhs);
    friend std::istream& operator>>(std::istream& in, String& rhs);
};

// 字符串连接：全局友元函数，lhs/rhs 的私有 mpStr 都能直接访问
String operator+(const String& lhs, const String& rhs) {
    int newLen = lhs.length() + rhs.length();
    char* buffer = new char[newLen + 1];
    std::strcpy(buffer, lhs.mpStr);
    std::strcat(buffer, rhs.mpStr);
    String result(buffer);
    delete[] buffer;
    return result;
}

// 输出运算符重载：全局友元，返回流的引用支持连续 <<
std::ostream& operator<<(std::ostream& out, const String& rhs) {
    out << rhs.mpStr;
    return out;
}

// 输入运算符重载：全局友元，返回流的引用支持连续 >>
std::istream& operator>>(std::istream& in, String& rhs) {
    char buffer[1024];
    in >> std::setw(static_cast<int>(sizeof(buffer))) >> buffer;  // 修正：setw 防越界
    delete[] rhs.mpStr;                   // 旧内存先还，再按输入长度重新分配
    rhs.mpStr = new char[std::strlen(buffer) + 1];
    std::strcpy(rhs.mpStr, buffer);
    return in;
}

// 验证代码：课件 10 第 6—7 页的测试 main，把 std::string 换成自定义 String
int main() {
    std::cout << std::boolalpha;

    // 测试构造函数和输出
    String s1("Hello");
    String s2("World");
    String s3;                             // 空字符串
    std::cout << "s1: " << s1 << '\n';
    std::cout << "s2: " << s2 << '\n';
    std::cout << "s3: \"" << s3 << "\"\n";

    // 测试拷贝构造
    String s4(s1);
    std::cout << "s4 (copy of s1): " << s4 << '\n';

    // 测试赋值
    s3 = s2;
    std::cout << "s3 (assigned s2): " << s3 << '\n';

    // 测试运算符+
    String s5 = s1 + s2;
    std::cout << "s1 + s2: " << s5 << '\n';

    // 测试[]
    std::cout << "s1[0]: " << s1[0] << '\n';
    s1[0] = 'h';
    std::cout << "after s1[0] = 'h': " << s1 << '\n';

    // 测试比较
    String s6("Hello");
    String s7("Hello");
    String s8("World");
    std::cout << "s6 == s7: " << (s6 == s7) << '\n';
    std::cout << "s6 != s8: " << (s6 != s8) << '\n';

    // 测试find：找不到返回 String::npos = -1
    String s9("Hello World");
    std::cout << "find \"World\" in s9: " << s9.find("World") << '\n';
    std::cout << "find \"abc\" in s9: " << s9.find("abc") << '\n';

    // 测试substr
    String s10("Programming");
    String sub1 = s10.substr(0, 4);
    String sub2 = s10.substr(4);
    std::cout << "substr(0, 4): " << sub1 << '\n';
    std::cout << "substr(4): " << sub2 << '\n';

    // 测试length和empty
    std::cout << "s10 length: " << s10.length() << '\n';
    std::cout << "s3 empty: " << s3.empty() << '\n';
    std::cout << "s3 length: " << s3.length() << '\n';

    // 测试c_str
    const char* cstr = s10.c_str();
    std::cout << "c_str(): " << cstr << '\n';

    // 测试输入
    std::cout << "input a string: ";
    String s11;
    std::cin >> s11;
    std::cout << "you typed: " << s11 << '\n';
    return 0;
}
