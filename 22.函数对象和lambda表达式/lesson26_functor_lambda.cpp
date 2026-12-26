// lesson26_functor_lambda.cpp：对照课件 22 第 1—7 页。
// 函数对象（仿函数）基础与保存状态、预定义函数对象、给 set 当模板参数、
// lambda 完整语法与三种捕获、适配 sort 的两种写法、课件的综合实战案例。
// set 是第 27 课时的关联容器，这里只看"函数对象类型怎么当模板参数"。
#include <algorithm>
#include <functional>
#include <iostream>
#include <set>
#include <vector>

struct AddFunctor {  // 课件 2.3：基础函数对象
    int operator()(int a, int b) const { return a + b; }
};

struct CountFunctor {  // 课件 2.4：用成员变量保存状态
    int count = 0;
    void operator()() {
        ++count;
        std::cout << "call #" << count << '\n';
    }
};

struct DescSort {  // 课件 2.5：自定义降序仿函数，给 set 当模板参数
    bool operator()(int a, int b) const { return a > b; }
};

struct GreaterTen {  // 课件第六节：可复用的筛选规则
    bool operator()(int val) const { return val > 10; }
};

int main() {
    std::cout << "== 1. functor basics ==\n";
    AddFunctor add;
    std::cout << "add(10,20) = " << add(10, 20) << '\n';
    CountFunctor cnt;
    cnt();
    cnt();
    cnt();
    std::cout << "state saved in the functor: count = " << cnt.count << "\n\n";

    std::cout << "== 2. functors as template arguments ==\n";
    std::set<int, DescSort> s1 = {1, 3, 2, 5, 4};
    std::cout << "set<int, DescSort>: ";
    for (int v : s1) std::cout << v << ' ';
    std::cout << '\n';
    std::set<int, std::greater<int>> s2 = {1, 3, 2, 5, 4};  // 预定义函数对象
    std::cout << "set<int, greater<int>>: ";
    for (int v : s2) std::cout << v << ' ';
    std::cout << "\n\n";

    std::cout << "== 3. lambda basics ==\n";
    auto hello = [] { std::cout << "Hello Lambda!" << '\n'; };
    hello();
    auto add2 = [](int a, int b) -> int { return a + b; };
    auto sub = [](int a, int b) { return a - b; };  // 返回类型自动推导
    std::cout << "add2(20,30) = " << add2(20, 30) << '\n';
    std::cout << "sub(50,10) = " << sub(50, 10) << "\n\n";

    std::cout << "== 4. captures: value / mutable / reference ==\n";
    int num = 100;
    auto byValue = [num] {
        // num = 200;  // 诊断题：值捕获默认只读，取消注释编译报错（见备案）
        std::cout << "value capture reads num = " << num << '\n';
    };
    byValue();
    auto byMutable = [num]() mutable {
        num = 200;  // 改的是 lambda 内部那份拷贝
        std::cout << "inside mutable lambda, num = " << num << '\n';
    };
    byMutable();
    std::cout << "after mutable lambda, outer num = " << num << '\n';
    auto byRef = [&num] { num = 200; };  // 引用捕获：改的就是原变量
    byRef();
    std::cout << "after reference lambda, outer num = " << num << "\n\n";

    std::cout << "== 5. lambdas and functors with sort ==\n";
    std::vector<int> v = {3, 1, 4, 2, 5};
    std::sort(v.begin(), v.end());
    std::cout << "ascending: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
    std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    std::cout << "lambda descending: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
    std::sort(v.begin(), v.end(), std::greater<int>());  // 第 25 课时的熟面孔
    std::cout << "greater<int>() descending: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << "\n\n";

    std::cout << "== 6. combined case (courseware final example) ==\n";
    std::vector<int> w = {5, 15, 8, 20, 12, 3};
    GreaterTen filter;
    std::cout << "elements > 10: ";
    for (int x : w) {
        if (filter(x)) std::cout << x << ' ';
    }
    std::cout << '\n';
    std::sort(w.begin(), w.end(), [](int a, int b) { return a % 2 < b % 2; });
    std::cout << "even-first custom sort: ";
    for (int x : w) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
