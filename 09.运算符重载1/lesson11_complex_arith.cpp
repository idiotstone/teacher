// lesson11_complex_arith.cpp：对照课件 09 第 1—8 页（运算符重载入门）。
// 内容：为什么需要重载；成员/全局两种写法；Complex 的 +、+=、==、前置++、后置++(int 占位)。
// operator* 特意用全局函数实现，演示 ::operator*(lhs, rhs) 的转换形式（练习里的 - 用成员写法，留给学员）。
#include <iostream>

class Complex {
public:
    Complex(int real = 0, int image = 0) : mreal(real), mimage(image) {}
    ~Complex() = default;

    // 加法：成员写法。c1 + c2 被编译器转换成 c1.operator+(c2)
    Complex operator+(const Complex& rhs) const {
        return Complex(mreal + rhs.mreal, mimage + rhs.mimage);
    }

    // 复合赋值：课件版本返回 void 也能用；这里返回 Complex&，
    // 与内置类型 (a += b) 返回左值保持一致，支持链式书写
    Complex& operator+=(const Complex& rhs) {
        mreal += rhs.mreal;
        mimage += rhs.mimage;
        return *this;
    }

    // 相等比较：只读成员，标 const（呼应第 10 课时的常成员方法）
    bool operator==(const Complex& rhs) const {
        return mreal == rhs.mreal && mimage == rhs.mimage;
    }

    // 前置++：先自增，再返回自己（返回引用，没有临时对象）
    Complex& operator++() {
        ++mreal;
        ++mimage;
        return *this;
    }

    // 后置++：int 占位参数只为和前置构成函数重载，本身没用处；
    // 先把旧值拷一份，再自增，返回的是旧值（返回对象，不是引用）
    Complex operator++(int) {
        Complex tmp(mreal, mimage);
        ++mreal;
        ++mimage;
        return tmp;
    }

    void show() const {
        std::cout << "real:" << mreal << " image:" << mimage << '\n';
    }

private:
    int mreal;
    int mimage;

    friend Complex operator*(const Complex& lhs, const Complex& rhs);
};

// 乘法：全局写法。c1 * c2 被编译器转换成 ::operator*(c1, c2)
// 复数乘法：(a+bi)(c+di) = (ac-bd) + (ad+bc)i
Complex operator*(const Complex& lhs, const Complex& rhs) {
    return Complex(lhs.mreal * rhs.mreal - lhs.mimage * rhs.mimage,
                   lhs.mreal * rhs.mimage + lhs.mimage * rhs.mreal);
}

int main() {
    Complex c1(10, 10);
    Complex c2(20, 20);
    std::cout << std::boolalpha;

    std::cout << "-- operator+ (member) --\n";
    Complex c3 = c1 + c2;                  // 编译器转换：c1.operator+(c2)
    std::cout << "c3 = c1 + c2: ";
    c3.show();
    Complex c4 = c1.operator+(c2);         // 显式写出编译器的转换，结果相同
    std::cout << "c1.operator+(c2): ";
    c4.show();

    std::cout << "-- operator* (global) --\n";
    Complex c7 = c1 * c2;                  // 编译器转换：::operator*(c1, c2)
    std::cout << "c7 = c1 * c2: ";
    c7.show();

    std::cout << "-- operator+= --\n";
    c4 += c3;                              // 编译器转换：c4.operator+=(c3)
    std::cout << "c4 += c3: ";
    c4.show();

    std::cout << "-- operator== --\n";
    std::cout << "c4 == c3: " << (c4 == c3) << '\n';

    std::cout << "-- prefix ++ --\n";
    Complex c5 = ++c4;                     // 编译器转换：c4.operator++()
    std::cout << "c5 = ++c4:\n";
    std::cout << "  c5: ";
    c5.show();
    std::cout << "  c4: ";
    c4.show();

    std::cout << "-- postfix ++ --\n";
    Complex c6 = c4++;                     // 编译器转换：c4.operator++(0)
    std::cout << "c6 = c4++:\n";
    std::cout << "  c6: ";
    c6.show();
    std::cout << "  c4: ";
    c4.show();
    return 0;
}
