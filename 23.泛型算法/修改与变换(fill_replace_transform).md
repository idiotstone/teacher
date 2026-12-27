
# 修改与变换：fill / replace / transform

一句话：**`fill` 把整个区间统一改成同一个值，`replace`/`replace_if` 在原地把符合条件的值替换掉；`transform` 把计算结果写到另一个目标位置——目标位置必须提前准备好足够的空间（或者用能自动扩容的插入迭代器），直接写进一个空容器的 `begin()` 是未定义行为，不是“自动帮你扩容”。**

示例源码：[lesson28_algorithms.cpp](lesson28_algorithms.cpp)（第 3 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "23.泛型算法/lesson28_algorithms.cpp" -o lesson28_algorithms.exe
./lesson28_algorithms.exe
```

预期输出（节选第 3 段）：
```
-- 3. fill / replace / transform --
after fill 100: 100 100 100 100 100
replace 2 -> 99: 1 99 3 99 1
replace odd -> 0: 0 0 0 0 0
squares: 1 4 9 16
```

## 1. fill：整个区间统一改值

```cpp
std::fill(f.begin(), f.end(), 100);   // 把整个 f 全部改成 100
```

## 2. replace / replace_if：按值 / 按条件原地替换

```cpp
std::replace(r.begin(), r.end(), 2, 99);                              // 所有值为 2 的都换成 99
std::replace_if(r.begin(), r.end(), [](int val) { return val % 2 != 0; }, 0);   // 所有奇数都换成 0
```

两者都是在原容器里原地修改，不需要额外的目标空间。

## 3. transform：写到另一个位置，目标空间要提前准备好

```cpp
std::vector<int> src = {1, 2, 3, 4};
std::vector<int> dst(src.size());     // 关键一步：先把 dst 撑到和 src 一样大
std::transform(src.begin(), src.end(), dst.begin(), [](int val) { return val * val; });
```

`transform` 把 `src` 里每个元素经过 lambda 计算后的结果，依次写到从 `dst.begin()` 开始的位置——它要求目标区间**已经有足够的空间**可以写，不会像 `push_back` 那样自动帮你扩容。如果 `dst` 是空的，`dst.begin()` 根本没有可写的位置，往这里写就是未定义行为。

安全的做法有两种：①像示例这样，提前构造一个大小合适的目标容器（`dst(src.size())`）；②使用 `std::back_inserter(dst)` 这种“插入迭代器”（需要 `#include <iterator>`），它每次被赋值都会调用 `dst.push_back(...)`，自动增长目标容器，不需要提前分配。

## 4. 插入迭代器：把"赋值"伪装成"插入"的巧妙设计

`std::back_inserter` 为什么能"骗过"算法、让它以为自己是在正常写入一个已有位置，这背后的原理值得理解一下：`back_inserter(dst)` 返回的是一种叫"插入迭代器"的特殊迭代器类型，它重载了 `operator*`、`operator=`、`operator++` 这些迭代器该有的操作——但重载后的 `operator=`（也就是算法执行 `*it = 值` 时真正调用的东西）并没有真的"赋值给某个位置"，而是在内部调用了 `dst.push_back(值)`；它的 `operator++` 则干脆什么都不做（因为 `push_back` 本身已经让容器往后"增长"了，不需要像普通迭代器那样手动往前挪）。`transform`、`copy` 这类算法完全不知道自己收到的是一个"正常"的迭代器还是这种"伪装"的插入迭代器，只是老老实实地按迭代器该有的语法去使用它——这是 C++ 泛型编程里一个很漂亮的设计：通过让一个类型"看起来像迭代器、实际做别的事"，把"目标容器需要自动增长"这个需求，无缝地插入到一套本来不知道"增长"为何物的算法体系里，算法本身完全不需要为了支持这种场景而修改。

## 5. 练习

1. 不预先调整 `dst` 的大小、也不用 `back_inserter`，直接对一个空的 `dst` 调用 `transform`，观察（或分析）会出现什么问题（提示：这是未定义行为的演示，重在理解原理）。
2. 改用 `std::back_inserter(dst)` 重做第 1 题，验证 `dst` 从空容器开始也能正确接收 `transform` 写入的所有结果。

## 6. 小结

1. `fill` 把整个区间统一改成同一个值；`replace`/`replace_if` 原地按值/按条件替换。
2. `transform` 把计算结果写到目标位置，目标空间必须提前准备好，不会自动扩容。
3. 想让目标容器自动增长，要用 `std::back_inserter` 这类插入迭代器，而不是直接传 `begin()`。
4. 插入迭代器的原理是重载 `operator=` 让它在内部调用 `push_back`，从而让不知道"自动增长"概念的通用算法，也能安全地写入一个会自动扩容的目标容器。
