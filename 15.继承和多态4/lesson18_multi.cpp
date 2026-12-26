// lesson18_multi.cpp：对照课件 15 第 1—13 页（多重继承与虚继承）。
// 第 1 段：多重继承的构造、析构顺序——多个基类按继承列表顺序构造，
//          与初始化列表书写顺序无关；析构顺序与构造相反。
// 第 2 段：菱形继承——间接基类 A 在派生类 D 里有两份，访问有歧义，
//          只能用作用域限定符访问，且浪费存储。
// 第 3 段：虚继承解决——B、C 虚继承 A 后，D 里只有一份 A；
//          由最派生类 D 在初始化列表里显式调用 A 的构造函数。
// 第 4 段（笔试加餐，课件 2.4）：普通基类与虚基类混用时，虚基类最先构造。
#include <iostream>

// ---------- 第 1 段：多重继承的构造析构顺序 ----------
class BaseA {
public:
    BaseA() { std::cout << "BaseA ctor\n"; }
    ~BaseA() { std::cout << "BaseA dtor\n"; }
};

class BaseB {
public:
    BaseB() { std::cout << "BaseB ctor\n"; }
    ~BaseB() { std::cout << "BaseB dtor\n"; }
};

class BaseC {
public:
    BaseC() { std::cout << "BaseC ctor\n"; }
    ~BaseC() { std::cout << "BaseC dtor\n"; }
};

class BaseD {
public:
    BaseD() { std::cout << "BaseD ctor\n"; }
    ~BaseD() { std::cout << "BaseD dtor\n"; }
};

class Derived : public BaseA, public BaseB, public BaseC {
public:
    Derived() : BaseC(), BaseB(), BaseA() {   // 初始化列表故意倒着写：
        std::cout << "Derived ctor\n";        // 构造顺序仍按继承列表
    }
    ~Derived() { std::cout << "Derived dtor\n"; }
};

// ---------- 第 2 段：菱形继承的问题 ----------
class A {
public:
    A(int a) : ma(a) { std::cout << "A ctor ma=" << ma << '\n'; }
    int ma;
};

class B : public A {
public:
    B(int a, int b) : A(a), mb(b) { std::cout << "B ctor mb=" << mb << '\n'; }
    int mb;
};

class C : public A {
public:
    C(int a, int c) : A(a), mc(c) { std::cout << "C ctor mc=" << mc << '\n'; }
    int mc;
};

class D : public B, public C {       // 菱形：D 里有两份 A（两份 ma）
public:
    D(int a1, int b, int a2, int c, int d) : B(a1, b), C(a2, c), md(d) {
        std::cout << "D ctor md=" << md << '\n';
    }
    int md;
};

// ---------- 第 3 段：虚继承解决菱形问题 ----------
class VA {
public:
    VA(int a) : ma(a) { std::cout << "VA ctor ma=" << ma << '\n'; }
    int ma;
};

class VB : virtual public VA {       // 虚继承：VA 是虚基类
public:
    VB(int a, int b) : VA(a), mb(b) { std::cout << "VB ctor mb=" << mb << '\n'; }
    int mb;
};

class VC : virtual public VA {
public:
    VC(int a, int c) : VA(a), mc(c) { std::cout << "VC ctor mc=" << mc << '\n'; }
    int mc;
};

class VD : public VB, public VC {    // 虚继承后 D 里只有一份 VA
public:
    VD(int a, int b, int c, int d) : VA(a), VB(a, b), VC(a, c), md(d) {
        std::cout << "VD ctor md=" << md << '\n';   // 最派生类 VD 负责初始化虚基类，
    }                                                // VB/VC 里写的 VA(a) 被忽略
    int md;
};

// ---------- 第 4 段：普通基类与虚基类混用 ----------
class Both : public BaseA, public BaseB, virtual public BaseC, virtual public BaseD {
public:
    Both() { std::cout << "Both ctor\n"; }
    ~Both() { std::cout << "Both dtor\n"; }
};

int main() {
    std::cout << "-- 1. multiple inheritance ctor/dtor order --\n";
    {
        std::cout << "(enter scope: construct Derived)\n";
        Derived d;
        std::cout << "(leave scope: destruct Derived)\n";
    }

    std::cout << "-- 2. diamond problem: two copies of A --\n";
    D d(1, 2, 3, 4, 5);               // A 被构造两次（经 B 一次、经 C 一次）
    // d.ma = 10;                    // 诊断题：d.ma 有两份，访问不明确
    d.B::ma = 10;                     // 只能作用域限定，访问两份中的某一份
    d.C::ma = 20;
    std::cout << "via B: ma = " << d.B::ma << '\n';
    std::cout << "via C: ma = " << d.C::ma << '\n';
    std::cout << "sizeof(A)=" << sizeof(A) << " sizeof(B)=" << sizeof(B)
              << " sizeof(C)=" << sizeof(C) << " sizeof(D)=" << sizeof(D)
              << "  (D holds two copies of A)\n";

    std::cout << "-- 3. virtual inheritance: one shared VA --\n";
    VD vd(1, 2, 3, 4);                // VA 只构造一次
    vd.ma = 10;                       // 无歧义，直接访问
    std::cout << "vd.ma = " << vd.ma << '\n';
    vd.VB::ma = 20;                   // 作用域访问的还是同一个 ma
    std::cout << "after vd.VB::ma = 20, vd.ma = " << vd.ma << '\n';
    vd.VC::ma = 30;
    std::cout << "after vd.VC::ma = 30, vd.ma = " << vd.ma << '\n';
    std::cout << "sizeof(VA)=" << sizeof(VA) << " sizeof(VB)=" << sizeof(VB)
              << " sizeof(VC)=" << sizeof(VC) << " sizeof(VD)=" << sizeof(VD)
              << "  (one shared VA in VD)\n";

    std::cout << "-- 4. virtual bases construct first --\n";
    {
        std::cout << "(enter scope: construct Both)\n";
        Both both;
        std::cout << "(leave scope: destruct Both)\n";
    }
    return 0;
}
