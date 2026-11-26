// ============================================================
// 预期编译【报错】示例 —— 课件 2.2：派生类访问基类 private 成员
//
// 结论：基类的 private 成员"能继承，但不能访问"。
//       注意不是 private 权限（自己能访问），而是根本不可访问。
//
// 编译：g++ -c error_base_private.cpp
// 预期错误：'int A::mc' is private within this context
// ============================================================
#include <iostream>
using namespace std;

class A
{
private:
    int mc = 33;   // 基类私有成员
};

class B : public A
{
public:
    void func()
    {
        cout << mc << endl;   // 错误！！！派生类不可访问基类的 private 成员
    }
};

int main()
{
    B b;
    b.func();
    return 0;
}
