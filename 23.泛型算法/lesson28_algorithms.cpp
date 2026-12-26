// lesson28_algorithms.cpp：对照课件 23《泛型算法》第 2—7 页。
// 第一部分：for_each（引用才能改）、find/find_if、max_element/min_element（第 2—3 页）。
// 第二部分：sort + unique：unique 只把重复元素挪到后面（伪删除，size 不变），
//           必须先 sort 再 unique，最后 erase 掉尾巴（第 3—4 页）。
// 第三部分：fill/replace/replace_if/transform——transform 的目标容器必须先留好空间（第 4—5 页）。
// 第四部分：remove/remove_if 的伪删除与 erase-remove 惯用法；accumulate 在 <numeric>（第 5 页）。
// 第五部分：list 用成员函数 sort()，内置仿函数 greater<int>（第 6 页）。
// 第六部分：课件第 7 页综合实战——乱序数组清洗：剔负数 -> 排序去重 -> 偶前奇后 -> 求和。
#include <algorithm>
#include <functional>
#include <iostream>
#include <list>
#include <numeric>
#include <vector>

void show(const char* label, const std::vector<int>& v) {
    std::cout << label;
    for (int n : v) std::cout << n << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << "-- 1. for_each / find --\n";
    std::vector<int> v = {1, 2, 3, 4, 5};
    std::for_each(v.begin(), v.end(), [](int val) { std::cout << val << ' '; });
    std::cout << '\n';
    std::for_each(v.begin(), v.end(), [](int& val) { val *= 2; });  // 引用才能改
    show("after times 2: ", v);

    std::vector<int> w = {10, 20, 30, 40};
    auto it = std::find(w.begin(), w.end(), 30);
    if (it != w.end()) std::cout << "find 30 -> " << *it << '\n';

    std::vector<int> x = {1, 3, 5, 8, 10};
    auto even = std::find_if(x.begin(), x.end(), [](int val) { return val % 2 == 0; });
    if (even != x.end()) std::cout << "first even -> " << *even << '\n';

    std::vector<int> m = {2, 9, 1, 5, 7};
    std::cout << "max = " << *std::max_element(m.begin(), m.end())
              << " min = " << *std::min_element(m.begin(), m.end()) << '\n';

    std::cout << "-- 2. sort / unique --\n";
    std::vector<int> s = {5, 2, 8, 1, 3};
    std::sort(s.begin(), s.end());                       // 默认升序
    show("sorted ascend: ", s);
    std::sort(s.begin(), s.end(), [](int a, int b) { return a > b; });
    show("sorted descend: ", s);

    std::vector<int> u = {1, 2, 2, 3, 3, 3};
    std::sort(u.begin(), u.end());                       // 前提：先有序
    auto newEnd = std::unique(u.begin(), u.end());       // 伪删除：只挪不删
    std::cout << "size after unique (unchanged) = " << u.size() << '\n';
    u.erase(newEnd, u.end());                            // 真正删掉尾巴
    show("after unique + erase: ", u);

    std::cout << "-- 3. fill / replace / transform --\n";
    std::vector<int> f(5);
    std::fill(f.begin(), f.end(), 100);
    show("after fill 100: ", f);

    std::vector<int> r = {1, 2, 3, 2, 1};
    std::replace(r.begin(), r.end(), 2, 99);             // 所有 2 换成 99
    show("replace 2 -> 99: ", r);
    std::replace_if(r.begin(), r.end(), [](int val) { return val % 2 != 0; }, 0);
    show("replace odd -> 0: ", r);

    std::vector<int> src = {1, 2, 3, 4};
    std::vector<int> dst(src.size());                    // 必须先留好空间
    std::transform(src.begin(), src.end(), dst.begin(), [](int val) { return val * val; });
    show("squares: ", dst);

    std::cout << "-- 4. remove / accumulate --\n";
    std::vector<int> d = {1, 2, 3, 4, 2, 5};
    d.erase(std::remove(d.begin(), d.end(), 2), d.end());            // erase-remove 惯用法
    show("after remove 2: ", d);
    d.erase(std::remove_if(d.begin(), d.end(), [](int val) { return val % 2 == 0; }), d.end());
    show("after remove even: ", d);

    std::vector<int> sumv = {1, 2, 3, 4, 5};
    int sum = std::accumulate(sumv.begin(), sumv.end(), 0);          // <numeric>，初始值 0
    int squareSum = std::accumulate(sumv.begin(), sumv.end(), 0,
                                    [](int total, int val) { return total + val * val; });
    std::cout << "sum = " << sum << " square sum = " << squareSum << '\n';

    std::cout << "-- 5. list member sort / greater --\n";
    std::list<int> lst = {3, 1, 2};
    // std::sort(lst.begin(), lst.end());  // 诊断题：list 是双向迭代器，取消注释编译报错
    lst.sort();                                          // 用成员函数版本
    std::cout << "list sorted: ";
    for (int n : lst) std::cout << n << ' ';
    std::cout << '\n';
    lst.sort(std::greater<int>());                       // 内置仿函数降序（第 26 课时）
    std::cout << "list descend: ";
    for (int n : lst) std::cout << n << ' ';
    std::cout << '\n';

    std::cout << "-- 6. data cleaning (courseware p7) --\n";
    std::vector<int> data = {2, -1, 3, 2, 5, -3, 4, 5, 1};
    data.erase(std::remove_if(data.begin(), data.end(), [](int val) { return val < 0; }),
               data.end());                                            // 1. 剔除负数
    std::sort(data.begin(), data.end());                               // 2. 排序去重
    data.erase(std::unique(data.begin(), data.end()), data.end());
    std::sort(data.begin(), data.end(), [](int a, int b) { return a % 2 < b % 2; });  // 3. 偶前奇后
    int total = std::accumulate(data.begin(), data.end(), 0);          // 4. 求和
    show("cleaned: ", data);
    std::cout << "total = " << total << '\n';
    return 0;
}
