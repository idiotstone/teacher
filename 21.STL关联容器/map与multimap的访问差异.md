
# map 与 multimap 的访问差异

一句话：**访问 `map` 里的键有三种方式——`find`（找不到返回 `end()`，不插入）、`at`（找不到抛异常，不插入）、`operator[]`（找不到就自动插入一个默认值！）——只有明确要写入或计数的场景才该用 `[]`，纯查询误用 `[]` 会悄悄改变容器的内容。**

示例源码：[lesson27_assoc.cpp](lesson27_assoc.cpp)（第 2 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "21.STL关联容器/lesson27_assoc.cpp" -o lesson27_assoc.exe
./lesson27_assoc.exe
```

预期输出（节选第 2 段）：
```
-- 2. map / multimap --
  li : 20
  zhang : 19
map: find li -> 20
map size before [] = 2
ages["wang"] = 0
map size after  [] = 3
multimap all (sorted by key):
  chinese : 90
  chinese : 95
  math : 88
chinese scores: 90 95
```

## 1. 三种访问方式，后果完全不同

| 操作 | 键不存在时 | 是否插入 | 适合场景 |
| --- | --- | --- | --- |
| `find(k)` | 返回 `end()` | 否 | 一般查询，配合判断使用 |
| `at(k)` | 抛 `std::out_of_range` | 否 | 确定这个键一定存在的受检访问 |
| `m[k]` | 创建一个默认值 | **是** | 明确要写入、或者要做计数 |

## 2. operator[] 的“坑”：查询也会插入

```cpp
std::map<std::string, int> ages;
ages["zhang"] = 18;
ages["li"] = 20;

std::cout << "map size before [] = " << ages.size() << '\n';   // 2
std::cout << "ages[\"wang\"] = " << ages["wang"] << '\n';       // 0（wang 不存在，自动插入默认值 0）
std::cout << "map size after  [] = " << ages.size() << '\n';    // 3！
```

`ages["wang"]` 看起来只是在“读”一个值，但 `wang` 这个键原本并不存在——`operator[]` 发现键不存在时，会**自动插入**一条“键为 wang、值为默认值（`int` 的默认值是 0）”的新记录，然后返回这个新插入的值。整个 `map` 的大小就这样从 2 变成了 3，而调用者可能根本没打算插入任何东西。**纯查询场景不要用 `[]`**，要用 `find` 或者 `at`。

## 3. m[k] += 1 是计数场景的合理用法

```cpp
std::map<std::string, int> wordCount;
wordCount["apple"] += 1;   // 第一次出现：自动插入 0，再加 1 变成 1
wordCount["apple"] += 1;   // 第二次出现：已经是 1，再加 1 变成 2
```

这正是 `[]` 这种“不存在就插入默认值”的设计被**合理利用**的场景——统计词频时，正好借助它“自动补 0”的副作用来简化代码，不用先判断键存不存在。

## 4. map 的元素类型是 pair<const Key, T>

```cpp
for (const auto& p : ages) {
    std::cout << p.first << " : " << p.second << '\n';   // first 是键，second 是值
}
```

遍历 `map` 得到的元素类型是 `std::pair<const Key, T>`——键（`first`）是 `const` 的，不能修改（修改键会破坏内部的排序结构）；值（`second`）可以修改。

## 5. 判断键是否存在的更明确写法：count 和 contains

除了 `find(k) != m.end()` 这种写法，`map`（以及 `set`）还提供了两个更直白地表达"只是想知道有没有这个键"的方法：

```cpp
if (ages.count("wang") > 0) { ... }   // count：对 map 来说，结果不是 0 就是 1（因为键唯一）
if (ages.contains("wang")) { ... }    // C++20 起：contains，语义最直接，返回 bool
```

`count` 在 `map`/`set`（键唯一的容器）上只会返回 `0` 或 `1`，虽然能用来判断存在性，但名字本身容易让人误以为是在"数个数"；`multimap`/`multiset` 上 `count` 才真正有"数一数到底有几个"的实际意义。如果只是想判断"这个键在不在"，C++20 引入的 `contains()` 是语义最直白的写法；在不要求 C++20 的代码里，`find(k) != end()` 仍然是最通用、兼容性最好的写法。

## 6. multimap：一键多值，没有 []，用 equal_range 批量查

```cpp
std::multimap<std::string, int> scores;
scores.insert({"chinese", 90});
scores.insert({"chinese", 95});
scores.insert({"math", 88});

// int x = scores["chinese"];   // 诊断题：multimap 没有 operator[]，编译错误

auto range = scores.equal_range("chinese");   // 返回一对迭代器，框住所有 "chinese" 的记录
for (auto it = range.first; it != range.second; ++it) {
    std::cout << it->second << ' ';   // 90 95
}
```

既然一个键可以对应多个值，`operator[]`（一个键只能对应一个位置）这种语义在 `multimap` 上根本说不通，所以标准库干脆没有给它提供 `[]`。要查一个键对应的**所有**值，用 `equal_range(key)`，它返回一对迭代器，框出这个键对应的所有记录的区间，遍历这个区间就能拿到全部结果。

## 7. 练习

1. 写一个"统计一段文字里每个单词出现次数"的函数，用 `map<std::string, int>` 加 `operator[] += 1` 的套路实现；再尝试用 `find` 改写同样的逻辑（手动判断键是否存在、不存在则插入、存在则更新），对比两种写法的代码量差异。
2. 给 `scores`（`multimap<std::string, int>`）增加几条 `"math"` 的记录，用 `equal_range` 取出所有 `"math"` 对应的分数并计算平均分。

## 8. 小结

1. `find`、`at`、`[]` 对“键不存在”的处理完全不同：`find`/`at` 不插入，`[]` 会自动插入默认值。
2. 纯查询场景不要用 `[]`，避免悄悄改变容器内容；计数场景（`m[k] += 1`）是 `[]` 这个特性的合理用法。
3. 判断键是否存在，`contains()`（C++20 起）语义最直白，`find(k) != end()` 兼容性最好，`count` 在键唯一的容器上只会是 0 或 1。
4. `map` 遍历得到 `pair<const Key, T>`，键只读、值可改。
5. `multimap` 一键多值，没有 `[]`，要查一个键的所有值用 `equal_range`。
