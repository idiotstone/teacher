
# list 成员 sort 与容器适配限制

一句话：**不是所有容器都能直接套用所有泛型算法——`list` 只有双向迭代器，不能直接用 `std::sort`（它要求随机访问迭代器），要用 `list` 自己的成员函数 `sort()`；`stack`/`queue`/`priority_queue` 没有迭代器，根本不能传给任何区间算法；`set`/`map` 的键是只读的，不能用会给元素赋值的算法（比如 `replace`）。**

示例源码：[lesson28_algorithms.cpp](lesson28_algorithms.cpp)（第 5、6 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "23.泛型算法/lesson28_algorithms.cpp" -o lesson28_algorithms.exe
./lesson28_algorithms.exe
```

预期输出（节选第 5、6 段）：
```
-- 5. list member sort / greater --
list sorted: 1 2 3 
list descend: 3 2 1 

-- 6. data cleaning (courseware p7) --
cleaned: 2 4 1 3 5 
total = 15
```

## 1. list 不能用 std::sort，要用自己的成员函数

```cpp
// std::sort(lst.begin(), lst.end());   // 诊断题：list 是双向迭代器，编译报错
lst.sort();                              // 正确：用 list 自己的成员函数
lst.sort(std::greater<int>());          // 也支持传比较器，用法和 std::sort 很像
```

诊断大意是“no match for 'operator-'”——`std::sort` 内部要能算出“两个迭代器之间差了几步”、要能一次跳过好几个位置，这些操作只有随机访问迭代器才支持，`list` 的迭代器只能一步步 `++`/`--`（双向迭代器），不满足要求。`list` 自己提供了一个同名的成员函数 `sort()`，内部用适合链表结构的方式实现排序（比如归并排序），不需要随机访问能力，接口用法（包括传自定义比较器）和 `std::sort` 很像。

### 1.1 为什么 list::sort 不直接复用 std::sort 的实现

一个自然的疑问是：既然两者接口这么像，为什么 `list` 不干脆内部调用 `std::sort`，而要单独写一份自己的排序逻辑？答案在于两者面对的"操作约束"完全不同：`std::sort` 之所以能做到平均 O(n log n)（通常用快速排序或类似算法实现），很大程度上依赖"能随机访问任意位置、能快速计算两个位置之间的距离"这些能力；`list` 完全没有这些能力，但它有自己独有的优势——链表节点可以通过**只改变指针指向**来重新排列顺序，完全不需要像数组那样"交换元素的值"。`list::sort()` 的典型实现是归并排序，这种排序方式天然只需要顺序访问（不需要随机跳跃），而且 `list` 可以借助"拼接链表片段只需要改指针"这个特性，让排序过程本身也异常高效——这正是"不同容器的底层结构决定了什么算法适合它"这条原则（参见《23.算法只认迭代器区间》第 4 节）的又一次体现：`list` 自己实现 `sort`，不是因为偷懒不想复用，而是因为链表结构本身配得上一套更贴合它特性的排序实现。

## 2. 没有迭代器的容器，根本不能传给区间算法

`stack`、`queue`、`priority_queue`（[20 课时讲过的容器适配器](../20.STL容器适配器/容器适配器是什么.md)）统一没有 `begin()`/`end()`，自然也无法传给任何需要迭代器区间的泛型算法。

## 3. set/map 的键不能用会赋值的算法

`set` 的元素、`map` 的键都是只读的——像 `replace` 这种需要往元素位置写入新值的算法，用在它们身上会直接编译报错（“assignment of read-only location”）。只读遍历、查找类的算法（`find`、`for_each` 的只读版本）仍然可以正常使用。

## 4. 综合案例：数据清洗四步

```cpp
data.erase(std::remove_if(data.begin(), data.end(), [](int val) { return val < 0; }), data.end());  // ① 剔除负数
std::sort(data.begin(), data.end());                                                                   // ② 排序
data.erase(std::unique(data.begin(), data.end()), data.end());                                          // ② 去重
std::sort(data.begin(), data.end(), [](int a, int b) { return a % 2 < b % 2; });                        // ③ 偶前奇后
int total = std::accumulate(data.begin(), data.end(), 0);                                               // ④ 求和
```

这个综合案例把本课时讲过的几个要点串在了一起：erase-remove 惯用法剔除负数、排序+unique+erase 的全局去重流程、自定义比较器实现“偶数优先”、`accumulate` 做统计——这正是泛型算法、lambda、容器三者配合使用的典型场景。

## 5. 判断"某个算法能不能用在某个容器上"的通用思路

把本课和《18.STL顺序容器1》《19.STL顺序容器2》《20.容器适配器》《21.STL关联容器》的内容汇总，可以提炼出一条判断算法与容器兼容性的通用思路，而不需要死记每一对具体的"行不行"：先问**这个算法需要什么类别的迭代器**（只需要顺序访问？还是需要随机访问？），再问**目标容器的迭代器属于哪个类别**（`vector`/`deque`/`array` 是随机访问，`list` 是双向，`forward_list` 只能单向），两者匹配才能直接用；再问**这个算法会不会修改元素本身**（比如 `replace`/`sort` 需要能写入元素），如果容器的元素是只读的（`set` 的元素、`map` 的键），这类算法就用不了；最后问**这个容器有没有迭代器**，适配器（`stack`/`queue`/`priority_queue`）根本没有，直接排除所有区间算法。按这四个问题过一遍，基本能推断出任意"算法 + 容器"组合能不能直接搭配使用，不需要死记一张穷举表。

## 6. 练习

1. 用上面第 5 节的四个问题，分析"能否对 `std::deque<int>` 直接使用 `std::sort`"，给出判断依据（提示：回顾《18.deque双端队列》里 `deque` 支持下标访问这一点）。
2. 补全本篇的综合案例，加上"把结果里的偶数都翻倍"这一步（可以用 `std::transform` 或 `std::for_each` 配合引用捕获实现），体会把多个泛型算法串联成一条数据处理流水线的写法。

## 7. 小结

1. `list` 不满足 `std::sort` 要求的随机访问迭代器，要用它自己的成员函数 `sort()`——这是因为链表结构更适合用归并排序这类只需顺序访问的算法，而不是偷懒不复用。
2. 容器适配器（`stack`/`queue`/`priority_queue`）没有迭代器，不能传给任何区间算法。
3. `set`/`map` 的键只读，不能用需要写入元素的算法（如 `replace`）。
4. 判断"算法能否用在某个容器上"，可以按"需要什么迭代器类别 → 容器提供什么类别 → 会不会修改元素 → 有没有迭代器"这个顺序依次排查，不需要死记穷举表。
5. 泛型算法 + lambda + 容器可以组合成完整的数据处理流水线，是 STL 模块的收官用法。
