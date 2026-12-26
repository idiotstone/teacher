// lesson12_complex_io.cpp：对照课件 09 第 8—12 页（输出/输入运算符重载）。
// << 和 >> 的左边是流对象，不是 Complex，所以只能写成全局函数，
// 类里用 friend 授权它们访问私有成员；返回流的引用，才能连续 << / >>。
// 程序含 cin，自动验证时用管道喂数据（交互上课时改为手输）：
//   printf '3 4 5 6\n' | ./lesson12_complex_io.exe
#include <iostream>

class Complex {
public:
    Complex(int real = 0, int image = 0) : mreal(real), mimage(image) {}

    Complex operator+(const Complex& rhs) const {
        return Complex(mreal + rhs.mreal, mimage + rhs.mimage);
    }

private:
    int mreal;
    int mimage;

    friend std::ostream& operator<<(std::ostream& out, const Complex& comp);
    friend std::istream& operator>>(std::istream& in, Complex& comp);
};

// 全局输出运算符重载：cout << c1 被编译器转换成 ::operator<<(cout, c1)
std::ostream& operator<<(std::ostream& out, const Complex& comp) {
    out << "real:" << comp.mreal << " image:" << comp.mimage;
    return out;                            // 返回流的引用，cout << c1 << c2 才接得上
}

// 全局输入运算符重载：cin >> c1 被编译器转换成 ::operator>>(cin, c1)
std::istream& operator>>(std::istream& in, Complex& comp) {
    in >> comp.mreal >> comp.mimage;       // friend 授权，才能直接访问私有成员
    return in;                             // 同理返回流的引用
}

int main() {
    Complex c1;
    Complex c2;
    std::cout << "input two complexes (real image real image): ";
    std::cin >> c1 >> c2;                              // 连续 >>，靠的就是返回流的引用
    std::cout << c1 << " + " << c2 << " = " << c1 + c2 << '\n';  // 连续 <<
    return 0;
}
