
# deque 双端队列

一句话：**`std::deque`（双端队列）既能像 `vector` 一样用下标随机访问，又能在头部和尾部都以 O(1) 的效率插入和删除**——`vector` 只有尾部插入删除快，头部操作是 O(n)；需要频繁在两端都操作、又要保留下标访问能力时，`deque` 是更合适的选择。

示例源码：[lesson24_list_deque.cpp](lesson24_list_deque.cpp)（第 2 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "18.STL顺序容器1/lesson24_list_deque.cpp" -o lesson24_list_deque.exe
./lesson24_list_deque.exe
```

## 1. 两端都能 O(1) 插入删除

```cpp
std::deque<int> dq;
dq.push_back(10);
dq.push_back(20);
dq.push_back(30);
dq.push_front(5);
dq.push_front(1);
// dq: 1 5 10 20 30
dq.pop_front();   // 删头
dq.pop_back();    // 删尾
```

`push_front`/`pop_front` 是 `vector` 根本没有的接口（`vector` 在头部插入/删除是 O(n)，非常低效）；`deque` 的头尾两端操作都是 O(1)。

## 2. 仍然支持下标访问

```cpp
std::cout << "front=" << dq.front() << " back=" << dq.back()
          << " dq[2]=" << dq[2] << " size=" << dq.size() << '\n';
```

和 `list` 不一样，`deque` 仍然支持 `operator[]` 随机访问（底层不是单一的连续内存块，而是分段存储，但对外表现得和连续容器类似，访问效率接近 O(1)）。

## 3. 分段存储：理解"既能两端快、又能随机访问"的关键

`deque` 能同时具备"两端 O(1)"和"支持下标"这两个 `vector`/`list` 各自只占一半的优点，秘诀在于它独特的内部结构——不是一块连续内存，也不是链表，而是**若干个固定大小的连续内存块（有时称为"缓冲区"），由一个额外的、存着每个块起始地址的索引数组统一管理**。可以想象成一本书被拆成若干册活页，每一册内部的页码是连续的，但册与册之间的物理位置不需要相连，只要有一张"目录"记录第几册放在哪里，就能快速翻到"全书第几页"（这正是 `operator[]` 怎么在分段存储下还能接近 O(1) 的原理：先用目录算出该落在哪一册，再在那一册内部按偏移量定位）。头部或尾部插入元素时，如果当前这一端的那一册还有空位，直接往里面写，不需要搬动任何已有元素；如果某一端的那一册满了，只需要新申请一册加入目录，同样不需要搬动其它元素——这正是两端操作能保持 O(1) 的原因。这个结构也解释了为什么 `deque` 中间位置的插入/删除仍然是 O(n)（因为插入/删除中间元素，仍然需要在某些"册"内部搬动元素，道理和 `vector` 的中间操作类似）。

## 4. erase/insert 和反向迭代器用法与 vector 一致

```cpp
dq.erase(dq.begin() + 1);
dq.insert(dq.begin() + 1, 99);

for (auto rit = dq.rbegin(); rit != dq.rend(); ++rit) {
    std::cout << *rit << ' ';   // 反向遍历
}
```

`deque` 的中间位置插入/删除接口和 `vector` 几乎一样（但中间操作同样是 O(n)，只有两端是 O(1)）；`rbegin()`/`rend()` 提供反向迭代器，可以倒着遍历容器，这个用法在顺序容器里是通用的。

## 5. 练习

1. 结合第 3 节的分段存储解释，说明为什么 `deque` 在头部 `push_front` 大量元素之后，原来通过下标访问的某个元素的地址（如果用指针取出来观察）可能会发生变化，但不会像 `vector` 扩容那样"整体搬家"。
2. 用 `std::deque<int>` 模拟一个"滑动窗口"场景：不断在尾部 `push_back` 新数据、在头部 `pop_front` 旧数据，同时保持窗口大小固定，体会这种场景为什么比用 `vector` 实现更合适。

## 6. 小结

1. `deque` 支持两端 O(1) 的插入删除（`push_front`/`pop_front`/`push_back`/`pop_back`），这是 `vector` 做不到的。
2. `deque` 仍然支持下标随机访问，这是 `list` 做不到的；三者各有取舍，要按实际需求选择。
3. `deque` 之所以能兼顾两者，依靠的是"若干连续内存块 + 一个索引目录"的分段存储结构，两端操作不需要搬动已有元素，但中间操作仍然是 O(n)。
4. `deque` 的中间插入/删除、反向遍历等接口和 `vector` 用法一致。
