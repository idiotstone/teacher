// lesson18_casts.cpp：对照课件 15 第 15—16 页（四种强制类型转换）。
// 重点讲透 static_cast 与 dynamic_cast；const_cast / reinterpret_cast
// 只演示安全用法，深入内容可先放。
// dynamic_cast 依赖 RTTI（g++ 默认开启）：基类必须至少有一个虚函数；
// 指针转换失败返回 nullptr，引用转换失败抛 std::bad_cast 异常。
#include <iostream>
#include <typeinfo>

class Base {
public:
    virtual ~Base() = default;        // 有虚函数：dynamic_cast 的前提
    virtual void speak() const { std::cout << "Base::speak\n"; }
};

class Derived : public Base {
public:
    void speak() const { std::cout << "Derived::speak\n"; }
    void derivedOnly() const { std::cout << "Derived::derivedOnly\n"; }
};

class Other : public Base {
public:
    void speak() const { std::cout << "Other::speak\n"; }
};

int main() {
    std::cout << "-- 1. static_cast --\n";
    double pi = 3.14;
    int truncated = static_cast<int>(pi);        // 基本类型转换：截断小数
    std::cout << "static_cast<int>(3.14) = " << truncated << '\n';
    Derived d;
    Base* up = static_cast<Base*>(&d);           // 继承结构从下到上：安全
    std::cout << "up-cast -> ";
    up->speak();
    Base* bp = &d;
    Derived* down = static_cast<Derived*>(bp);   // 从上到下：能编译但不做检查，
    std::cout << "static down-cast (no check) -> ";  // 对象不是 Derived 时是隐患
    down->derivedOnly();

    std::cout << "-- 2. dynamic_cast (needs virtual function + RTTI) --\n";
    Base* p1 = &d;
    Derived* ok = dynamic_cast<Derived*>(p1);    // 实际对象是 Derived：成功
    if (ok != nullptr) {
        std::cout << "p1 -> Derived ok: ";
        ok->derivedOnly();
    }
    Base b;
    Base* p2 = &b;
    Derived* fail = dynamic_cast<Derived*>(p2);  // 实际对象是 Base：失败
    if (fail == nullptr) {
        std::cout << "p2 -> Derived fails: nullptr\n";
    }
    Other other;
    Base* p3 = &other;
    Derived* fail2 = dynamic_cast<Derived*>(p3); // 兄弟类型之间同样失败
    if (fail2 == nullptr) {
        std::cout << "p3 -> Derived fails: nullptr\n";
    }
    try {                                        // 引用版失败：抛 std::bad_cast
        Derived& dr = dynamic_cast<Derived&>(*p2);
        dr.derivedOnly();
    } catch (const std::bad_cast& e) {
        std::cout << "reference cast throws: " << e.what() << '\n';
    }

    std::cout << "-- 3. const_cast --\n";
    int normal = 30;
    const int* cp = &normal;                     // 加 const：安全
    int* wp = const_cast<int*>(cp);              // 去 const：对象本身不是
    *wp = 40;                                    // const 才能改，这里安全
    std::cout << "after const_cast write, normal = " << normal << '\n';
    // const int fixed = 10;
    // int* bad = const_cast<int*>(&fixed);
    // *bad = 20;                  // 未定义行为：原本就是 const 的对象不能改

    std::cout << "-- 4. reinterpret_cast --\n";
    int num = 65;                                // 小端机器上首字节是 0x41
    char* byte0 = reinterpret_cast<char*>(&num); // 按字节重新解释，最危险
    std::cout << "first byte of 65 as int = " << static_cast<int>(*byte0) << '\n';
    // using FuncPtr = void (*)();
    // FuncPtr f = reinterpret_cast<FuncPtr>(&num);  // 函数指针转换：危险，不做
    return 0;
}
