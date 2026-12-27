# set 与 multiset

一句话：**`std::set` 按比较规则自动排序、并且自动去重（键唯一）；`std::multiset` 允许重复的键，但多了一个“删一个”还是“删全部”的选择——`erase(迭代器)` 只删一个，`erase(值)` 把所有等价的都删掉。**

示例源码：[lesson27_assoc.cpp](lesson27_assoc.cpp)（第 1 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "21.STL关联容器/lesson27_assoc.cpp" -o lesson27_assoc.exe
./lesson27_assoc.exe
```

预期输出（节选第 1 段）：
```
-- 1. set / multiset --
set after insert 3 1 2 1: 1 2 3
set: found 2
set after erase(2): 1 3
lower_bound(3) = 3
upper_bound(3) = 4
multiset after insert 1 2 1 2: 1 1 2 2
multiset count(1) = 2
multiset after erase(find(1)): 1 2 2
multiset after erase(1) all: 2 2
```

## 1. set：自动排序 + 自动去重

```cpp
std::set<int> s;
s.insert(3);
s.insert(1);
s.insert(2);
s.insert(1);       // 重复插入 1：没有效果
// s 的内容：1 2 3（有序，去重）
```

关联容器不像顺序容器那样“插在哪个位置”由你指定——`set` 内部按比较规则（默认 `<`）自动维护顺序，插入一个已经存在的键，什么都不会发生。`set` 内部通常用平衡搜索树实现（增删查都是 O(log n)），这是主流实现方式，但不是语言标准强制规定的唯一结构。

> `set` 里的元素是只读的：`*s.begin() = 9;` 会编译报错（“assignment of read-only location”）。想“修改”一个元素，只能先删除旧值再插入新值——因为元素本身就是排序依据，不能让它在容器内部悄悄变成不该在的位置。

## 2. lower_bound / upper_bound：有序容器的区间查找

```cpp
std::set<int> s2 = {1, 2, 3, 4, 5};
*s2.lower_bound(3);   // 3：第一个“不小于 3”的位置
*s2.upper_bound(3);   // 4：第一个“大于 3”的位置
```

`lower_bound(x)` 找到第一个“大于等于 x”的元素，`upper_bound(x)` 找到第一个“严格大于 x”的元素——这正是 `set` 有序的好处：不需要遍历整个容器就能做区间查询，这是 `unordered_set` 做不到的（无序容器没有这两个接口）。

### 2.1 用 lower_bound/upper_bound 组合实现区间查询

这两个方法组合起来，正好能快速框定"落在某个范围内的所有元素"，而不需要遍历整个容器挨个比较：

```cpp
std::set<int> s3 = {1, 3, 5, 7, 9, 11};
auto low = s3.lower_bound(4);   // 第一个 >= 4 的：5
auto high = s3.upper_bound(9);  // 第一个 > 9 的：11
for (auto it = low; it != high; ++it) {
    std::cout << *it << ' ';     // 5 7 9：落在 [4, 9] 区间内的元素
}
```

这个套路的时间复杂度是 O(log n + k)（`k` 是结果集合的大小），因为定位 `lower_bound`/`upper_bound` 各是 O(log n)（基于内部平衡树结构），之后只需要顺着区间走一遍——这比遍历整个容器逐一判断"是否落在区间内"（那样是 O(n)）要高效得多，尤其当容器很大、符合条件的元素相对较少时。

## 3. multiset：允许重复，但删除要分清“一个”还是“全部”

```cpp
std::multiset<int> ms = {1, 2, 1, 2};   // 1 1 2 2：允许重复
ms.count(1);              // 2：有两个 1

ms.erase(ms.find(1));     // 只删一个：先 find 定位到具体某一个，erase(迭代器)
ms.erase(1);              // 删掉所有等于 1 的元素：erase(值)
```

`erase` 的两种重载含义完全不同：传一个**值**，删掉所有等价于这个值的元素；传一个**迭代器**，只删掉这一个迭代器指向的具体元素。这是很容易出错的一点：如果本意是“只删一个”，一定要先 `find` 拿到迭代器，再用 `erase(迭代器)`；直接 `erase(值)` 会把所有重复的都删光。

## 4. 安全删除：先判断 find 有没有找到

```cpp
auto it = ms.find(5);
if (it != ms.end()) {
    ms.erase(it);
}
```

不管是 `set` 还是 `multiset`，`find` 找不到时返回 `end()`——对 `end()` 调用 `erase` 是未定义行为，删除之前必须先判断 `find` 的结果是不是 `end()`。

## 5. 练习

1. 用 `lower_bound`/`upper_bound` 组合，从一个 `std::set<int>` 中快速取出所有落在 `[20, 50]` 区间内的元素，并和"遍历整个容器逐个判断"的写法做对比，理解两者在大容器下的效率差异。
2. 在 `multiset` 上故意写错 `erase`（本意只想删一个，却直接写成 `erase(值)`），观察容器内容的变化，验证"用错重载会误删所有重复项"这个坑。

## 6. 小结

1. `set` 自动排序、自动去重，元素本身只读；`multiset` 允许重复键。
2. `lower_bound`/`upper_bound` 是有序容器才有的区间查询接口，无序容器没有；两者组合起来能高效地框定一个区间内的所有元素。
3. `erase(值)` 删除所有等价元素；`erase(迭代器)` 只删除一个，两者含义不同，别用错。
4. 删除前要先用 `find` 判断找没找到，避免对 `end()` 调用 `erase`。
