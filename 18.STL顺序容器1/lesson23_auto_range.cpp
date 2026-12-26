// lesson23_auto_range.cpp：课件外补充——auto 类型推导与范围 for。
// 课件 18/19 的示例代码直接用了 auto 和范围 for，但前面的课时没有讲过，第 23 课时开头补上。
// 输出为英文 ASCII，方便任何终端查看。
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::cout << "-- auto: the compiler deduces the type from the initializer --\n";
    auto count = 42;                 // int
    auto price = 9.9;                // double
    auto name = std::string("Tom");  // std::string
    std::cout << "count=" << count << " price=" << price << " name=" << name << "\n\n";

    std::cout << "-- auto saves us from long iterator types --\n";
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::vector<int>::iterator it1 = vec.begin();  // 完整类型：一长串
    auto it2 = vec.begin();                        // 同一个类型，让编译器写
    *it1 *= 10;
    *it2 *= 10;                                     // 两个迭代器都指向首元素
    std::cout << "vec[0] after two '*it *= 10': " << vec[0] << "\n\n";

    std::cout << "-- range for: three forms --\n";
    std::vector<int> scores = {1, 2, 3, 4, 5};
    int lastCopy = 0;
    for (int x : scores) lastCopy = x + 100;  // 值形式：x 只是元素的副本
    std::cout << "last copy saw " << lastCopy << ", 'for (int x : ...)' left the vector unchanged: ";
    for (int x : scores) std::cout << x << ' ';
    std::cout << '\n';
    for (int& x : scores) x += 100;  // 引用形式：改的是元素本身
    std::cout << "after 'for (int& x : scores) x += 100;' elements grew: ";
    for (int x : scores) std::cout << x << ' ';
    std::cout << '\n';
    long long total = 0;
    for (const int& x : scores) total += x;  // 只读不拷贝：遍历大对象的习惯写法
    std::cout << "sum via 'for (const int& x : scores)': " << total << "\n\n";

    std::cout << "-- range for is sugar for a begin()/end() loop --\n";
    std::cout << "range for : ";
    for (int x : scores) std::cout << x << ' ';
    std::cout << '\n';
    std::cout << "iterator  : ";
    for (auto it = scores.begin(); it != scores.end(); ++it) std::cout << *it << ' ';
    std::cout << '\n';
    return 0;
}
