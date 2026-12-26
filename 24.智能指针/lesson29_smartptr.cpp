// lesson29_smartptr.cpp：对照课件 24《智能指针》第 2—6 页。
// 第一部分：unique_ptr 独占——make_unique 创建、move 转移所有权、get/reset、数组形式。
//           拷贝被删除（注释里的诊断题，取消注释编译报错，见备案）。
// 第二部分：shared_ptr 引用计数——make_shared 创建、拷贝 +1、reset -1、归零释放。
//           裸指针重复管理两个 shared_ptr 的坑只做静态分析（课件 4.5，注释里的错误写法）。
// 第三部分：weak_ptr 观察——不增加计数、expired/lock；不能直接解引用（诊断题）。
// 第四部分：循环引用对照——shared_ptr 互指：析构永远不来（泄漏）；
//           换 weak_ptr：作用域结束两个析构都打印。用析构打印安全演示，不开 sanitizer。
#include <iostream>
#include <memory>

struct BadB;                            // 先声明后定义：A 里要存指向 B 的指针

struct BadA {                           // 循环引用的反面教材：互相持 shared_ptr
    std::shared_ptr<BadB> b;
    ~BadA() { std::cout << "  ~BadA()\n"; }
};

struct BadB {
    std::shared_ptr<BadA> a;
    ~BadB() { std::cout << "  ~BadB()\n"; }
};

struct GoodB;                           // 正面教材：一侧改用 weak_ptr

struct GoodA {
    std::weak_ptr<GoodB> b;             // 弱引用：观察不持有
    ~GoodA() { std::cout << "  ~GoodA()\n"; }
};

struct GoodB {
    std::weak_ptr<GoodA> a;
    ~GoodB() { std::cout << "  ~GoodB()\n"; }
};

int main() {
    std::cout << "-- 1. unique_ptr --\n";
    std::unique_ptr<int> p1 = std::make_unique<int>(100);   // C++14 起的标准创建方式
    std::cout << "*p1 = " << *p1 << '\n';
    // std::unique_ptr<int> p2 = p1;    // 诊断题：拷贝被删除，取消注释编译报 deleted function
    std::unique_ptr<int> p3 = std::move(p1);                // 允许移动：所有权转给 p3
    if (!p1) std::cout << "p1 is null after move\n";        // 移动后源指针置空
    int* raw = p3.get();                                    // get()：借用裸指针，只看不抢
    std::cout << "raw points to " << *raw << '\n';
    p3.reset();                                             // reset()：立刻释放并置空
    if (!p3) std::cout << "p3 is null after reset\n";
    std::unique_ptr<int[]> arr = std::make_unique<int[]>(3);
    arr[0] = 10;
    arr[2] = 30;
    std::cout << "arr: " << arr[0] << ' ' << arr[1] << ' ' << arr[2] << '\n';

    std::cout << "-- 2. shared_ptr --\n";
    std::shared_ptr<int> sp1 = std::make_shared<int>(100);
    std::cout << "count = " << sp1.use_count() << '\n';     // 1
    std::shared_ptr<int> sp2 = sp1;                         // 拷贝共享，计数 +1
    std::cout << "count = " << sp1.use_count() << '\n';     // 2
    sp2.reset();                                            // 放弃一份，计数 -1
    std::cout << "count = " << sp1.use_count() << '\n';     // 1
    std::cout << "sp1.unique() = " << sp1.unique() << '\n'; // 1 = 独占
    // 诊断题（只静态分析，不做可运行文件）：裸指针被两个 shared_ptr 重复管理
    // int* raw2 = new int(10);
    // std::shared_ptr<int> a(raw2);
    // std::shared_ptr<int> b(raw2);     // 两套独立计数，作用域结束重复 delete，程序崩溃

    std::cout << "-- 3. weak_ptr --\n";
    std::shared_ptr<int> sp = std::make_shared<int>(88);
    std::weak_ptr<int> wp = sp;                             // 弱引用绑定，计数不变
    std::cout << "count = " << sp.use_count() << '\n';      // 1
    if (!wp.expired()) {
        std::shared_ptr<int> locked = wp.lock();            // 先提升为 shared_ptr 才能用
        std::cout << "locked value = " << *locked << '\n';
    }
    // std::cout << *wp;                 // 诊断题：weak_ptr 不能解引用，取消注释编译报错
    sp.reset();
    if (wp.expired()) std::cout << "resource expired\n";

    std::cout << "-- 4. cycle: shared leaks / weak fixes --\n";
    std::cout << "enter bad scope (shared_ptr cycle)\n";
    {
        auto pa = std::make_shared<BadA>();
        auto pb = std::make_shared<BadB>();
        pa->b = pb;
        pb->a = pa;                        // 计数各为 2，出作用域各剩 1：谁也等不到 0
    }
    std::cout << "left bad scope (no ~BadA/~BadB above = leaked)\n";
    std::cout << "enter good scope (weak_ptr breaks cycle)\n";
    {
        auto pa = std::make_shared<GoodA>();
        auto pb = std::make_shared<GoodB>();
        pa->b = pb;
        pb->a = pa;                        // weak_ptr 不计数：出作用域计数归零，正常析构
    }
    std::cout << "left good scope (both destructors printed above)\n";
    return 0;
}
