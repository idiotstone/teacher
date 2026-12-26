// lesson23_vector.cpp：对照课件 18 第 1—4 页上半（第 1 节 vector）。
// 覆盖：常用构造、下标/迭代器/范围 for 三种遍历、push_back/pop_back/insert/erase、
// size 与 capacity 的区别、reserve 预留空间、resize 改元素个数。
#include <iostream>
#include <vector>

template <typename C>
void print(const char* label, const C& coll) {
    std::cout << label << ": ";
    for (const auto& x : coll) std::cout << x << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << "== 1. construction ==\n";
    std::vector<int> v1 = {10, 20, 30};  // 初始化列表
    std::vector<int> v2(4);              // 4 个元素，值初始化为 0
    std::vector<int> v3(4, 7);           // 4 个元素，全是 7
    std::vector<int> v4(v1);             // 拷贝构造
    print("v1 = {10,20,30}", v1);
    print("v2(4)         ", v2);
    print("v3(4, 7)      ", v3);
    print("v4(v1)        ", v4);
    std::cout << '\n';

    std::cout << "== 2. three ways to traverse ==\n";
    std::cout << "index    : ";
    for (std::size_t i = 0; i < v1.size(); ++i) std::cout << v1[i] << ' ';
    std::cout << '\n';
    std::cout << "iterator : ";
    for (std::vector<int>::iterator it = v1.begin(); it != v1.end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';
    std::cout << "range for: ";
    for (const auto& x : v1) std::cout << x << ' ';
    std::cout << '\n';
    for (auto& x : v1) x *= 2;  // 迭代器/引用都能改元素
    print("after *2 ", v1);
    std::cout << '\n';

    std::cout << "== 3. push_back / pop_back / insert / erase ==\n";
    std::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    print("after push_back 1,2,3", v);       // 1 2 3
    v.pop_back();
    print("after pop_back       ", v);       // 1 2
    v.insert(v.begin(), 0);
    print("insert 0 at begin    ", v);       // 0 1 2
    v.insert(v.begin() + 2, 3, 99);
    print("insert 3x99 at idx 2 ", v);       // 0 1 99 99 99 2
    v.insert(v.end(), {50, 60});
    print("insert {50,60} at end", v);       // 0 1 99 99 99 2 50 60
    v.erase(v.begin() + 1);
    print("erase index 1        ", v);       // 0 99 99 99 2 50 60
    v.erase(v.begin() + 1, v.begin() + 4);
    print("erase range [1,4)    ", v);       // 0 2 50 60
    std::cout << '\n';

    std::cout << "== 4. size vs capacity ==\n";
    std::vector<int> grow;
    for (int i = 1; i <= 9; ++i) {
        grow.push_back(i);
        std::cout << "after push_back(" << i << "): size=" << grow.size()
                  << " capacity=" << grow.capacity() << '\n';
    }
    std::vector<int> planned;
    planned.reserve(16);
    std::cout << "after reserve(16): size=" << planned.size()
              << " capacity=" << planned.capacity() << '\n';
    for (int i = 1; i <= 5; ++i) planned.push_back(i);
    std::cout << "after 5 push_back : size=" << planned.size()
              << " capacity=" << planned.capacity() << " (no reallocation)\n";
    print("before resize     ", planned);    // 1 2 3 4 5
    planned.resize(8, 0);
    print("after resize(8,0) ", planned);    // 1 2 3 4 5 0 0 0
    planned.resize(3);
    print("after resize(3)   ", planned);    // 1 2 3
    std::cout << "size=" << planned.size() << " capacity=" << planned.capacity()
              << " (resize never shrinks capacity)\n";
    return 0;
}
