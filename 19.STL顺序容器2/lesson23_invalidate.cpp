// lesson23_invalidate.cpp：对照课件 19 第 1—2 页上半（第 1 节 迭代器失效）。
// 安全演示：全程不解引用任何已失效的迭代器——扩容只观察 data() 地址有没有搬家，
// 删除只用课件给的正确写法 it = v.erase(it)。
// 错误示范（erase 后继续用旧迭代器）是未定义行为，只做静态分析，见第 23 课时备案。
#include <iostream>
#include <vector>

int main() {
    std::cout << "== 1. growth without reserve: the whole array moves ==\n";
    std::vector<int> v;
    v.push_back(1);
    const int* base = v.data();
    std::cout << "after push_back(1): capacity=" << v.capacity() << " data at "
              << static_cast<const void*>(base) << '\n';
    for (int i = 2; i <= 5; ++i) {
        v.push_back(i);
        const int* now = v.data();
        std::cout << "after push_back(" << i << "): capacity=" << v.capacity()
                  << " data at " << static_cast<const void*>(now);
        if (now != base) {
            std::cout << "  <-- moved, old iterators dangle\n";
            base = now;
        } else {
            std::cout << '\n';
        }
    }

    std::cout << "\n== 2. growth with reserve: no move, iterators stay valid ==\n";
    std::vector<int> planned;
    planned.reserve(8);
    const int* base2 = planned.data();
    for (int i = 1; i <= 8; ++i) planned.push_back(i);
    std::cout << "8 push_back after reserve(8): data at "
              << static_cast<const void*>(planned.data());
    if (planned.data() == base2) {
        std::cout << " (same address, no reallocation)\n";
    } else {
        std::cout << " (moved, unexpected!)\n";
    }

    std::cout << "\n== 3. erase returns the next valid iterator ==\n";
    std::vector<int> w = {1, 2, 3, 4, 5, 6, 7, 8};
    std::cout << "before: ";
    for (int x : w) std::cout << x << ' ';
    std::cout << '\n';
    for (auto it = w.begin(); it != w.end(); ) {
        if (*it % 2 == 0) {
            it = w.erase(it);  // 接住返回值：指向被删元素的下一个
            std::cout << "erased one even number, size=" << w.size() << '\n';
        } else {
            ++it;              // 没删除才手动前进一步
        }
    }
    std::cout << "after removing all evens: ";
    for (int x : w) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
