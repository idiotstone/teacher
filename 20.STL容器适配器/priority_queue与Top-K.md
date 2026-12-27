
# priority_queue 与 Top-K

一句话：**`std::priority_queue` 内部是一个堆，默认是“大顶堆”——`top()` 永远是当前最大的元素；要换成“小顶堆”需要在模板参数里显式指定底层容器和比较器 `priority_queue<T, vector<T>, greater<T>>`。求“最大的 K 个”这种 Top-K 问题，反直觉但好用的做法是维护一个大小为 K 的小顶堆——堆顶就是当前“能进来的最低门槛”。**

示例源码：[lesson25_adapters.cpp](lesson25_adapters.cpp)（第 3、4 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "20.STL容器适配器/lesson25_adapters.cpp" -o lesson25_adapters.exe
./lesson25_adapters.exe
```

预期输出：
```
== 3. priority_queue: max-heap by default ==
top: 9
drain (descending): 9 8 5 2 1 
with greater<int>, top is the smallest: 2

== 4. Top-K with a heap of size k ==
nums: 3 2 1 5 6 4 8 7 9 
largest 3 (from min-heap): 7 8 9 
smallest 3 (from max-heap): 3 2 1 
```

## 1. 默认大顶堆：top() 永远是最大值

```cpp
std::priority_queue<int> pq;
pq.push(5); pq.push(2); pq.push(8); pq.push(1); pq.push(9);
pq.top();   // 9：当前堆里最大的
```

依次弹出（`pop` 一次、`top` 一次）会按**降序**吐出来：`9 8 5 2 1`。插入和取出最值都是 O(log n)。

## 2. 三件套模板参数：换成小顶堆

```cpp
std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
```

`priority_queue` 的完整模板参数是“元素类型、底层容器类型、比较器类型”这三件套。`std::greater<int>` 是 `<functional>` 头文件里预定义的一个“比较器”，把默认的“谁大谁先出”颠倒成“谁小谁先出”——加上它之后，`top()` 变成当前堆里**最小**的元素。只写 `std::greater<int>` 而不补上中间的底层容器类型是不行的，必须把三个参数都显式写全。

> `std::greater<int>` 具体是什么、为什么它能当模板参数用，属于“函数对象”的内容，这里先学会用，后续课时再深入讲原理。

## 3. Top-K：求最大的 K 个，反而要用小顶堆

```cpp
std::vector<int> topK(const std::vector<int>& nums, std::size_t k) {
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) minHeap.pop();   // 超过 k 个，踢掉最小的
    }
    ...
}
```

这是最容易想反的一点：要留住“最大的 K 个”，直觉上好像该用大顶堆——但大顶堆的 `pop()` 弹掉的恰恰是**最大值**，这会把你想保留的宝贝给扔了。正确的做法是：**用一个大小始终保持为 K 的小顶堆**，堆顶就是“当前已经留下来的这 K 个数里最小的那一个”，相当于一道“门槛”——新来的数只要比这个门槛大，就有资格挤进堆里，挤进去之后立刻把门槛（原来的堆顶，也就是最小的那个）踢出去。遍历完所有数据，堆里剩下的就是目前为止见过的最大 K 个。

反过来，求“最小的 K 个”就该用**大顶堆**，道理对称：堆顶是“当前已经留下的 K 个数里最大的那个”，新数据比它小才有资格顶替它。

## 4. 为什么比“全排序再取前 K 个”更划算

把所有数据先排序再取前 K 个，复杂度是 O(n log n)；用大小固定为 K 的堆去“筛选”，复杂度是 O(n log k)——当数据总量 n 很大、但只要很少的 k 个结果时（比如从百万条记录里找出分数最高的 10 个），O(n log k) 比 O(n log n) 划算得多。

## 5. 这种"门槛式"筛选思路的更一般价值

Top-K 问题里"维护一个固定大小的堆，用堆顶充当动态更新的门槛"这个思路，不只适用于"求最大/最小的 K 个"这一类问题，还能推广到很多"只关心一部分极值、不需要对全部数据排序"的场景——比如实时监控系统里"始终维护当前最近一段时间内最慢的 10 次请求"，或者推荐系统里"始终维护当前排名前 100 的候选内容"：这些场景的共同特征是数据不断到来（可能量很大，甚至是无限的数据流），但只需要维护一个小规模的"精英集合"，而不需要（也不可能）对全部历史数据进行完整排序。理解了"小顶堆 + 固定容量 + 门槛淘汰"这套组合拳，就掌握了一类在实际工程里很常见的流式数据处理模式，不只是刷题技巧。

## 6. 练习

1. 把本篇的 `topK` 函数改成求"最小的 K 个"，验证是否需要把小顶堆换成大顶堆，并说明原因。
2. 用本篇第 5 节提到的"门槛式"思路，设计一个（口述思路即可，不要求完整实现）"持续接收数据流、始终维护当前出现频率最高的 5 个单词"的方案，说明堆在其中扮演的角色。

## 7. 小结

1. `priority_queue` 默认是大顶堆，`top()` 是当前最大值；要换成小顶堆要写全三件套模板参数并指定 `std::greater<T>`。
2. 求最大的 K 个要用小顶堆（堆顶是门槛，淘汰当前最小的）；求最小的 K 个反过来用大顶堆。
3. 维护大小固定为 K 的堆来做 Top-K，复杂度是 O(n log k)，当总数据量远大于 K 时比排序取前 K 个更划算。
4. "固定大小的堆 + 门槛淘汰"这个思路可以推广到很多流式数据、只关心部分极值的实际工程场景，不只是算法题技巧。
