
# 排序与去重：sort / unique / erase

一句话：**`sort` 对区间排序；`unique` 只是把“相邻的”重复元素往前挪，并不会真的删除、容器大小也不变（伪删除）**——要做到“全局去重”，必须先 `sort` 让相同的值挨在一起，再用 `unique` 把它们挪到前面，最后用 `erase` 把挪到后面的“垃圾”真正删掉；但 `unique` 本身的职责只是“合并相邻重复”，不是非要先排序不可。

示例源码：[lesson28_algorithms.cpp](lesson28_algorithms.cpp)（第 2 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "23.泛型算法/lesson28_algorithms.cpp" -o lesson28_algorithms.exe
./lesson28_algorithms.exe
```

预期输出（节选第 2 段）：
```
-- 2. sort / unique --
sorted ascend: 1 2 3 5 8
sorted descend: 8 5 3 2 1
size after unique (unchanged) = 6
after unique + erase: 1 2 3
```

## 1. sort：要求随机访问迭代器

```cpp
std::sort(s.begin(), s.end());                                   // 默认升序
std::sort(s.begin(), s.end(), [](int a, int b) { return a > b; }); // 自定义降序
```

`std::sort` 要求传入的迭代器支持随机访问（比如 `vector`、`array`、`deque` 的迭代器），`list` 这类只有双向迭代器的容器不能直接用 `std::sort`（取消注释会报类似“no match for 'operator-'”的诊断——`sort` 内部需要计算迭代器之间的距离、跳着移动，双向迭代器做不到这些）。

## 2. unique 是“伪删除”：只挪位置，size 不变

```cpp
std::vector<int> u = {1, 2, 2, 3, 3, 3};
std::sort(u.begin(), u.end());                     // 先排序，让相同值相邻
auto newEnd = std::unique(u.begin(), u.end());     // 把重复的往后挪
std::cout << u.size();   // 6：size 完全没变！
u.erase(newEnd, u.end());                           // 真正删掉挪到后面的“垃圾”
```

`unique` 扫描区间，把“相邻且相等”的元素合并成一个，保留下来的元素挤到前面，返回新的逻辑结束位置；但**容器的大小一点都没变**——输出里 `size after unique (unchanged) = 6` 就是明证，原来 6 个元素，`unique` 之后 `size()` 还是 6。真正要缩小容器，必须紧接着调用 `erase(newEnd, u.end())`，把 `newEnd` 到原来 `end()` 之间那些“垃圾”数据真正删除。

`unique` 的这种"伪删除"设计和《18.vector的增删与remove-erase惯用法》里 `std::remove` 的理由完全一致——通用算法只能操作迭代器区间，不了解具体容器的内部结构，没法自己完成"真正改变容器大小"这件事，这部分职责必须交回给容器自己的 `erase`。

## 3. “unique 必须先排序”是针对“全局去重”这个流程说的，不是 unique 本身的硬性前提

`unique` 本身只处理**相邻**的重复元素——如果本来就只是想合并连续出现的重复值（比如 `1 1 2 2 1 1` 变成 `1 2 1`），不需要先排序，`unique` 直接就能处理。只有当目标是“整个容器范围内去重”（要求所有相同的值都合并，不管它们原来在哪个位置），才需要先 `sort` 把相同值排到一起，这样“相邻”和“全局”才能画等号。

## 4. 完整的去重三部曲，和为什么顺序不能乱

```cpp
std::sort(u.begin(), u.end());                      // ① 排序：相同的值挨在一起
auto newEnd = std::unique(u.begin(), u.end());      // ② 合并相邻重复，挪到前面
u.erase(newEnd, u.end());                             // ③ 真正删除挪到后面的垃圾
```

这三步的顺序不能颠倒：如果先 `unique` 再 `sort`，由于原始数据里相同值不一定相邻，`unique` 只能合并"碰巧相邻"的那部分重复，不会是全局去重的结果；如果忘了第③步 `erase`，容器大小和内容看起来仍然包含那些本该删除的"垃圾"数据（虽然逻辑上不会被当作有效数据处理，但依然占用着内存、影响遍历）。这整套"排序 → 去重合并 → 真正删除"的三步，是 STL 里"组合几个各司其职的小算法完成一个复合目标"这种设计风格的典型案例，值得作为固定模板记住。

## 5. 练习

1. 不先排序，直接对一个乱序且有重复值的 `vector<int>` 调用 `unique`，观察结果和"先排序再 unique"的结果有什么不同，验证"unique 只处理相邻重复"这条规则。
2. 用 `list` 的成员函数 `sort()`（见[list成员sort与容器适配限制](list成员sort与容器适配限制.md)）配合 `std::unique` 和 `list::erase`，在一个 `std::list<int>` 上实现同样的全局去重流程。

## 6. 小结

1. `sort` 需要随机访问迭代器，`list` 这类容器不能直接用，要用它自己的成员函数。
2. `unique` 是伪删除：只把相邻重复元素往前挪，容器大小不变，必须配合 `erase` 才能真正删除——这和 `remove` 伪删除的设计理由完全一致。
3. “先排序再 unique”是实现“全局去重”这个流程的做法，不是 `unique` 这个函数本身的强制要求——它本身只处理相邻重复。
4. "排序 → 去重合并 → 真正删除"三步顺序不能颠倒，这是 STL 组合小算法完成复合目标的典型范例。
