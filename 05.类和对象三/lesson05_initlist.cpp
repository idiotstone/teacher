// lesson05_initlist.cpp：对照课件 05 第 5—7 页。
// 第一部分：初始化列表里 mb 写在前，实际却先构造 ma——顺序由成员定义决定。
// 第二部分：引用成员和 const 成员必须用初始化列表，构造函数体内赋值编译不过。
// 注意：课件里 ma(mb) 读到未初始化值的写法课堂不运行（读取未初始化的值是未定义行为），
// 这里用会打印自己构造顺序的 Member 类安全地展示同样的顺序规则。
#include <iostream>

class Member {
public:
    explicit Member(const char* tag) : tag_(tag) {
        std::cout << "构造成员 " << tag_ << '\n';
    }
private:
    const char* tag_;
};

class Test {
public:
    Test() : mb_("mb"), ma_("ma") {}   // 初始化列表里 mb 写在前面
private:
    Member ma_;   // 定义在前：实际先初始化
    Member mb_;   // 定义在后：实际后初始化
};

class Need {
public:
    // ma 是引用、mb 是 const：只能在初始化列表给初值。
    // 把它们挪到构造函数体里写 ma = ref; mb = value; 会编译失败（诊断题见备案）。
    Need(int& ref, int value) : ma(ref), mb(value), mc(value * 2) {}
    void show() const { std::cout << "mb=" << mb << " mc=" << mc << '\n'; }
private:
    int& ma;      // 引用成员：必须初始化（这里绑定 main 的变量，不悬空）
    const int mb; // const 成员：必须初始化
    int mc;
};

int main() {
    std::cout << "-- 初始化顺序：看定义顺序，不看列表书写顺序 --\n";
    Test t;
    int value = 10;
    std::cout << "-- 引用成员和 const 成员必须走初始化列表 --\n";
    Need n(value, 5);
    n.show();
    return 0;
}
