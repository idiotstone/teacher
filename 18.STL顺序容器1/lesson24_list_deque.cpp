// lesson24_list_deque.cpp：对照课件 18 第 4—11 页（第 2 节 list、第 3 节 deque），
// 以及课件 19 第 2—6 页（forward_list、array，只做介绍）。
// 重点观察：list 删除别的节点后 keep 迭代器仍然有效（迭代器稳定）；
// deque 两端 O(1) 增删、支持下标；forward_list 只有 _after 系列；array 定长可整体赋值。
#include <array>
#include <deque>
#include <forward_list>
#include <iostream>
#include <list>

template <typename C>
void print(const char* label, const C& coll) {
    std::cout << label << ": ";
    for (const auto& x : coll) std::cout << x << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << "== 1. list: doubly linked list ==\n";
    std::list<int> lst = {1, 2, 3, 4, 5, 3, 6};
    print("initial              ", lst);   // 1 2 3 4 5 3 6
    lst.remove(3);                          // 删除所有值为 3 的元素
    print("remove(3)            ", lst);   // 1 2 4 5 6
    lst.erase(lst.begin());                 // 删除第一个元素
    print("erase(begin)         ", lst);   // 2 4 5 6
    auto keep = lst.begin();
    ++keep;                                  // keep 指向 5
    lst.erase(lst.begin());                  // 删掉另一个节点 2
    std::cout << "after erasing another node, kept iterator still reads: " << *keep << '\n';
    for (std::list<int>::iterator it = lst.begin(); it != lst.end(); ++it) {
        *it *= 2;                            // 迭代器修改元素
    }
    print("after *it *= 2       ", lst);   // 8 10 12
    lst.push_front(1);
    lst.push_back(99);
    print("push_front(1)/back(99)", lst);  // 1 8 10 12 99

    std::cout << "\n== 2. deque: double-ended queue ==\n";
    std::deque<int> dq;
    dq.push_back(10);
    dq.push_back(20);
    dq.push_back(30);
    dq.push_front(5);
    dq.push_front(1);
    print("push_back 10,20,30 + push_front 5,1", dq);   // 1 5 10 20 30
    std::cout << "front=" << dq.front() << " back=" << dq.back()
              << " dq[2]=" << dq[2] << " size=" << dq.size() << '\n';
    dq.pop_front();
    dq.pop_back();
    print("after pop_front/pop_back", dq);   // 5 10 20
    dq.erase(dq.begin() + 1);
    print("after erase index 1    ", dq);   // 5 20
    dq.insert(dq.begin() + 1, 99);
    print("after insert 99 at idx 1", dq);  // 5 99 20
    std::cout << "reverse: ";
    for (auto rit = dq.rbegin(); rit != dq.rend(); ++rit) {
        std::cout << *rit << ' ';            // 反向迭代器：20 99 5
    }
    std::cout << '\n';

    std::cout << "\n== 3. forward_list: one-way links (intro) ==\n";
    std::forward_list<int> fl = {1, 3};
    fl.push_front(0);
    print("after push_front(0)   ", fl);   // 0 1 3
    fl.insert_after(fl.begin(), 2);
    print("insert_after(begin, 2)", fl);   // 0 2 1 3
    fl.erase_after(fl.begin());
    print("erase_after(begin)    ", fl);   // 0 1 3

    std::cout << "\n== 4. array: fixed-size, zero overhead (intro) ==\n";
    std::array<int, 5> arr = {1, 2, 3, 4, 5};
    std::array<int, 5> copy = {};
    copy = arr;                              // 原生数组不能整体赋值，array 可以
    std::cout << "size=" << arr.size() << " front=" << arr.front()
              << " back=" << arr.back() << " at(2)=" << arr.at(2)
              << " data()[1]=" << arr.data()[1] << '\n';
    copy[0] = 100;
    std::cout << "after copy[0]=100: copy[0]=" << copy[0]
              << " arr[0]=" << arr[0] << " (deep copy)\n";
    arr.fill(0);
    print("after fill(0)", arr);             // 0 0 0 0 0
    return 0;
}
