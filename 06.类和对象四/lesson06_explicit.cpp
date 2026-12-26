// lesson06_explicit.cpp：对照课件 06 第 8—10 页 explicit 关键字。
// Test 未加 explicit：t2 = 30 会隐式构造临时对象，合法但容易藏 bug；
// Strict 加了 explicit：禁止隐式构造，只能显式写 Strict(50) 或 Strict(60)。
// 注释掉的两行是诊断题：取消注释后只编译观察诊断，不运行。
#include <iostream>

class Test {
public:
    Test(int value = 10) : ma_(value) {}
    int value() const { return ma_; }
private:
    int ma_;
};

class Strict {
public:
    explicit Strict(int value = 10) : ma_(value) {}
    int value() const { return ma_; }
private:
    int ma_;
};

int main() {
    Test t2;
    t2 = 30;                     // 隐式构造 Test(30) 临时对象再赋值：能编译
    std::cout << "Test t2 = " << t2.value() << '\n';

    Strict s1(40);               // 显式构造：一直都可以
    // Strict s2 = 50;           // 诊断题：拷贝初始化式的隐式构造被禁止
    // s1 = 60;                  // 诊断题：赋值前的隐式构造同样被禁止
    Strict s3(50);               // 想构造就明写参数
    s1 = Strict(60);             // 显式写出临时对象：允许
    std::cout << "Strict s1 = " << s1.value() << " s3 = " << s3.value() << '\n';
    return 0;
}
