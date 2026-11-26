// ============================================================
// 课件 2.2：三种继承方式对"外部"的影响 —— 用编译器自证
//
// B : public    A   对外仍是 "is-a"（B 可以当作 A 用）
// C : protected A   对外不再是 "is-a"
// D : private   A   对外不再是 "is-a"
//
// 但在三个派生类【内部】，ma 都可以访问 —— 这正是课件三张表的共同点。
//
// static_assert 是编译期断言：下面三条断言能编译通过，
// 就等于编译器亲自证明了"只有 public 继承对外保持 is-a"。
// 借鉴第 1 节课"用 nm 看符号自证语言规则"的思路。
//
// 编译运行：g++ -std=c++17 three_ways.cpp -o three_ways.exe && three_ways.exe
// ============================================================
#include <iostream>
#include <type_traits>
using namespace std;

class A
{
public:
    int ma = 1;
};

class B : public A      { public: void f() { cout << "B 内部访问 ma = " << ma << endl; } };
class C : protected A   { public: void f() { cout << "C 内部访问 ma = " << ma << endl; } };
class D : private A     { public: void f() { cout << "D 内部访问 ma = " << ma << endl; } };

int main()
{
    // 编译期断言：只有 public 继承对外还能把派生类指针转成基类指针
    static_assert( is_convertible<B*, A*>::value, "public 继承：对外仍是 A");
    static_assert(!is_convertible<C*, A*>::value, "protected 继承：对外不是 A");
    static_assert(!is_convertible<D*, A*>::value, "private 继承：对外不是 A");

    cout << "三条 static_assert 全部通过：\n";
    cout << "  -> 只有 public 继承对外保持 is-a 关系\n";
    cout << "  -> 三种继承在派生类内部都能访问 ma\n\n";

    B b; C c; D d;
    b.f(); c.f(); d.f();

    return 0;
}
