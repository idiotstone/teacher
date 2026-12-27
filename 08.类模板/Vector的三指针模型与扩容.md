
# Vector 的三指针模型与扩容

一句话：**自实现的 `Vector<T>` 用三个指针 `_first`、`_last`、`_end` 划出“已用元素区”和“总容量区”：`size = _last - _first`，`capacity = _end - _first`；满了就按二倍策略重新申请一块更大的内存，把旧元素逐个搬过去。**

示例源码：[lesson22_vector.cpp](lesson22_vector.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "08.类模板/lesson22_vector.cpp" -o lesson22_vector.exe
./lesson22_vector.exe
```

预期输出（节选容量增长部分）：
```
initial: size=0 capacity=1
push_back(1): size=1 capacity=1
push_back(2): size=2 capacity=2
push_back(3): size=3 capacity=4
push_back(4): size=4 capacity=4
push_back(5): size=5 capacity=8
...
```

![Vector 的三指针模型](images/vector_three_pointers.svg)

## 1. 三个指针划出两个区间

```
_first             _last                 _end
  |                  |                     |
  v                  v                     v
  [有效元素...........][未使用容量..........)
```

- `_first`：这块内存的起始地址。
- `_last`：最后一个有效元素的**后面一个位置**（不是最后一个元素本身）。
- `_end`：已申请内存的**后面一个位置**。

由此：`size()` 是 `_last - _first`（有多少个有效元素），`capacity()` 是 `_end - _first`（总共申请了多少个位置）。空容器是 `_last == _first`；满容器是 `_last == _end`。

这个三指针模型并不是教学演示自创的玩具设计——真正的 `std::vector` 在主流标准库实现（libstdc++、libc++）里内部也大致是这三个指针（或者等价的“起始地址 + size + capacity”三元组），`size()`、`capacity()`、`empty()` 这些成员函数在真实实现里也是对这几个指针做简单的算术，没有更神秘的机制。理解这个模型，基本上就理解了 `std::vector` 的核心存储布局。

## 2. 扩容的四个步骤

```cpp
template<typename T>
void Vector<T>::reSize() {
    int oldCap = _end - _first;
    int newCap = (oldCap == 0) ? 1 : oldCap * 2;   // ① 决定新容量
    T* newArr = new T[newCap];                      // ② 申请新内存
    int sz = _last - _first;
    for (int i = 0; i < sz; ++i)
        newArr[i] = _first[i];                       // ③ 逐元素拷贝到新内存
    delete[] _first;                                 // ④ 释放旧内存
    _first = newArr;
    _last = _first + sz;
    _end = _first + newCap;
}
```

① 决定新容量 → ② 申请更大空间 → ③ 按元素复制旧内容 → ④ 释放旧数组，最后更新三个指针。扩容之后，**旧的地址已经失效**：任何在扩容之前保存的指向容器内部的指针、引用，扩容之后都不能再用（第 23 课时的“迭代器失效”会继续展开这一点）。

## 3. 为什么是“二倍扩容”，不是“每次多加固定个数”

选择“容量不够就翻倍”而不是“每次固定多加 10 个”，是一个关于平均性能的经典权衡，值得算一笔账：假设从空容器开始，一直 `push_back` 直到达到 `n` 个元素。

- **按固定数量扩容**（比如每次 `+10`）：总共要扩容大约 `n/10` 次，每次扩容都要把当前已有的全部元素重新拷贝一遍，拷贝的元素总数量级是 `10 + 20 + 30 + ... ≈ n²/20`——总拷贝次数随 `n` 的**平方**增长，`n` 越大，单次 `push_back` 的平均代价越高。
- **按倍数扩容**（比如每次 `×2`）：总共只需要扩容大约 `log₂n` 次，每次扩容拷贝的元素数量是 `1, 2, 4, 8, ..., n`，这是一个等比数列，总和大约是 `2n`——摊到每一次 `push_back` 头上，平均只需要常数次拷贝操作。

这个结论在算法分析里称为“均摊复杂度”（amortized complexity）：虽然某一次具体的 `push_back`（恰好触发扩容的那一次）代价很高，但把所有的 `push_back` 放在一起平均，每次的平均代价是 `O(1)`（常数）——这正是 `std::vector::push_back` 被称为“均摊 O(1)”而不是简单的“O(1)”的原因，也是标准库选择倍数扩容策略（不同实现倍数不完全一致，常见是 1.5 或 2）而不是固定增量的根本原因。

## 4. capacity 和 size 是两件事，不要混用

初学者常把“数组有多大”和“数组里存了多少个有效元素”混为一谈。`Vector<T>` 的设计恰恰要把这两者分开管理：

| 概念 | 对应指针算式 | 含义 |
| --- | --- | --- |
| `size()` | `_last - _first` | 当前真正存着的有效元素个数 |
| `capacity()` | `_end - _first` | 不触发扩容、最多能再放多少元素（含当前已用的） |

`push_back` 之前要先判断 `size() == capacity()`（满了）才触发 `reSize()`；只要 `size() < capacity()`，新元素可以直接写到 `_last` 指向的位置，不需要分配新内存，这也是为什么“均摊之后”大多数 `push_back` 代价很低——绝大多数调用根本不触发扩容。如果一个使用场景已经提前知道大概需要多少元素，调用标准库 `vector` 的 `reserve(n)`（提前把 `capacity` 扩到至少 `n`，但不改变 `size`）可以一次性避免掉中途多次扩容搬迁的开销——这是本课没有要求实现、但值得知道其存在和用途的标准库接口。

## 5. operator[] 的检查和标准库不一样

```cpp
T& Vector<T>::operator[](int index) {
    if (index < 0 || index >= size()) {
        std::cout << "vector subscript out of range..." << '\n';
        exit(1);     // 教学版：主动检查并退出
    }
    return _first[index];
}
```

本演示的 `operator[]` 主动做了越界检查，是为了教学时能清楚看到“越界”这件事发生了；真正的 `std::vector::operator[]` **不做**越界检查，访问越界是未定义行为——标准库里负责检查越界并抛异常的是 `at()`，第 23 课时会对照着讲。示例最后一行 `vec[99] = 0;` 会打印越界信息后以退出码 1 结束程序，这是**预期行为**，不是程序崩溃。

## 6. 练习

1. 把扩容策略从“二倍”改成“每次固定 `+4`”，用一个较大的 `n`（比如循环 `push_back` 1000 次）统计两种策略各自触发了多少次 `reSize()`，直观感受均摊复杂度的差异。
2. 实现一个简化版的 `reserve(int n)`：如果 `n` 大于当前 `capacity()`，就扩容到至少 `n`，但不改变 `size()` 和已有元素；说明这个接口对“提前知道元素数量”的场景有什么好处。

## 7. 小结

1. `_first`、`_last`、`_end` 三个指针划出“有效元素区”和“总容量区”，`size`/`capacity` 由它们的差值算出，这正是真实 `std::vector` 实现的核心存储模型。
2. 扩容分四步：决定新容量、申请新内存、逐元素搬过去、释放旧内存，最后更新三个指针；扩容会让地址变化，之前保存的指向容器内部的指针/引用全部失效。
3. 二倍（或类似倍数）扩容是为了把拷贝总量控制在和 `n` 同阶，而不是固定增量下和 `n²` 同阶，这是“均摊 O(1)”这个说法成立的原因；`reserve` 能在提前预知规模的场景下进一步减少扩容次数。
4. 公式 `oldCap * 2` 在初始容量为 0 时要特殊处理，否则扩容形同虚设。
5. 本演示的 `operator[]` 主动检查越界并退出，只是教学用途；标准库的 `operator[]` 不检查，检查越界要用 `at()`。
