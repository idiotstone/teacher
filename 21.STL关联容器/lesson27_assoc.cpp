// lesson27_assoc.cpp：对照课件 21《STL 关联容器》第 3—10 页。
// 第一部分：set 去重有序、lower_bound/upper_bound；multiset 可重复，
//           erase(值) 删全部、erase(find(x)) 只删一个（课件第 4 页易错点）。
// 第二部分：map 键值对（元素是 pair）、[] 的坑——访问不存在的键会自动插入默认值
//           （课件第 5 页 5.4）；multimap 没有 []，用 equal_range 批量查（课件第 5—6 页）。
// 第三部分：仿函数自定义降序（课件 22 第 2.5 节的 DescSort、课件 21 第 8—9 页的 MyComp，
//           同一个用法）；unordered_set 更快但无序，遍历顺序与编译器/库版本相关。
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_set>

// 上一课时（第 26 课时）讲过的仿函数：重载 operator()，set 把它当排序规则。
// 写成 const 成员方法：排序规则只读，呼应第 10 课时的 const 成员方法。
struct MyComp {
    bool operator()(int a, int b) const { return a > b; }  // 降序
};

template <typename Container>
void printAll(const char* label, const Container& c) {
    std::cout << label;
    for (const auto& v : c) std::cout << v << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << "-- 1. set / multiset --\n";
    std::set<int> s;
    s.insert(3);
    s.insert(1);
    s.insert(2);
    s.insert(1);                       // 重复插入：自动去重
    printAll("set after insert 3 1 2 1: ", s);
    if (s.find(2) != s.end()) std::cout << "set: found 2\n";
    s.erase(2);                        // set 键唯一：按值删就是删那一个
    printAll("set after erase(2): ", s);

    std::set<int> s2 = {1, 2, 3, 4, 5};
    std::cout << "lower_bound(3) = " << *s2.lower_bound(3) << '\n';  // 第一个 >= 3
    std::cout << "upper_bound(3) = " << *s2.upper_bound(3) << '\n';  // 第一个 >  3
    // *s.begin() = 9;                 // 诊断题：set 元素只读，取消注释编译报 read-only

    std::multiset<int> ms;
    ms.insert(1);
    ms.insert(2);
    ms.insert(1);
    ms.insert(2);
    printAll("multiset after insert 1 2 1 2: ", ms);
    std::cout << "multiset count(1) = " << ms.count(1) << '\n';
    ms.erase(ms.find(1));              // 只删一个 1：erase(迭代器)
    printAll("multiset after erase(find(1)): ", ms);
    ms.insert(1);
    ms.insert(1);
    ms.erase(1);                       // 删掉所有 1：erase(值)
    printAll("multiset after erase(1) all: ", ms);

    std::cout << "-- 2. map / multimap --\n";
    std::map<std::string, int> ages;
    ages["zhang"] = 18;
    ages["li"] = 20;
    ages["zhang"] = 19;                // 键已存在：覆盖旧值
    for (const auto& p : ages)         // map 的元素是 pair<const string, int>
        std::cout << "  " << p.first << " : " << p.second << '\n';
    auto it = ages.find("li");
    if (it != ages.end()) std::cout << "map: find li -> " << it->second << '\n';

    std::cout << "map size before [] = " << ages.size() << '\n';
    std::cout << "ages[\"wang\"] = " << ages["wang"] << '\n';  // 坑：不存在则插入默认值 0
    std::cout << "map size after  [] = " << ages.size() << '\n';

    std::multimap<std::string, int> scores;
    scores.insert({"chinese", 90});    // 三种写法插入的都是 pair
    std::pair<std::string, int> p = std::make_pair("chinese", 95);
    scores.insert(p);
    scores.insert(std::make_pair("math", 88));
    std::cout << "multimap all (sorted by key):\n";
    for (const auto& kv : scores)
        std::cout << "  " << kv.first << " : " << kv.second << '\n';
    auto range = scores.equal_range("chinese");   // 一键多值：批量查
    std::cout << "chinese scores:";
    for (auto rit = range.first; rit != range.second; ++rit)
        std::cout << ' ' << rit->second;
    std::cout << '\n';
    // int x = scores["chinese"];       // 诊断题：multimap 没有 []，取消注释编译报错

    std::cout << "-- 3. custom sort / unordered --\n";
    std::set<int, MyComp> desc = {1, 3, 2, 5, 4};
    printAll("set<int, MyComp> descend: ", desc);      // 5 4 3 2 1

    std::unordered_set<int> us;
    us.insert(5);
    us.insert(2);
    us.insert(8);
    us.insert(2);                      // 去重照常生效
    printAll("unordered_set traversal: ", us);         // 顺序不保证，别拿去对答案
    if (us.find(2) != us.end()) std::cout << "unordered_set: found 2\n";
    us.erase(5);
    printAll("unordered_set after erase(5): ", us);
    return 0;
}
