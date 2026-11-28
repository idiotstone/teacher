// ============================================================
// 课件 2.1 / 2.2：公有继承的访问限定 + 派生类对象的内存
//
// class A 里有 public / protected / private 三种成员，
// class B : public A 公有继承后：
//   ma -> 派生类中仍是 public：派生类内、外部都能访问
//   mb -> 派生类中仍是 protected：派生类内能访问，外部不能
//   mc -> 派生类中"能继承但不可访问"：内外都不能访问
//
// 文件里被注释掉的 cout 都是"取消注释就编译报错"的教学点。
// 配套 error_base_private.cpp / error_outer_access.cpp 现场演示报错原文。
//
// 编译运行：g++ public_inherit.cpp -o public_inherit.exe && public_inherit.exe
// ============================================================
#include <iostream>
using namespace std;

class A
{
public:
    int ma = 11;
protected:
    int mb = 22;
private:
    int mc = 33;
};

class B : public A   // 公有继承（最常用的继承方式）
{
public:
    void func()
    {
        cout << "派生类内访问 ma = " << ma << endl;   // OK：public
        cout << "派生类内访问 mb = " << mb << endl;   // OK：protected
        // cout << mc << endl;   // 错误：基类 private，派生类不可访问
    }
public:
    int md = 44;
};

int main()
{
    B b;

    cout << "外部访问 b.ma = " << b.ma << endl;   // OK：公有继承后仍是 public
    // cout << b.mb << endl;   // 错误：protected 外部不能访问
    // cout << b.mc << endl;   // 错误：private 外部不能访问
    b.func();

    // 下列数值是当前 GCC 的实测结果；对象填充和具体大小由编译器决定。
    cout << "sizeof(A) = " << sizeof(A) << endl;
    cout << "sizeof(B) = " << sizeof(B) << endl;

    return 0;
}
