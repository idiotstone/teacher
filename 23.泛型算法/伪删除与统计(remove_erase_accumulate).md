
# 伪删除与统计：remove / erase / accumulate

一句话：**`remove`/`remove_if` 和 `unique` 一样是“伪删除”——只挪位置、不改变容器大小，必须配合 `erase` 组成“erase-remove 惯用法”才能真正删除**；`accumulate` 在 `<numeric>` 头文件里（不是 `<algorithm>`），它的初始值不只是“起点”，还决定了整个累加过程用什么类型计算，选错类型可能导致结果被截断。

示例源码：[lesson28_algorithms.cpp](lesson28_algorithms.cpp)（第 4 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "23.泛型算法/lesson28_algorithms.cpp" -o lesson28_algorithms.exe
./lesson28_algorithms.exe
```

预期输出（节选第 4 段）：
```
-- 4. remove / accumulate --
after remove 2: 1 3 4 5
after remove even: 1 3 5
sum = 15 square sum = 55
```

## 1. erase-remove 惯用法

```cpp
d.erase(std::remove(d.begin(), d.end(), 2), d.end());
d.erase(std::remove_if(d.begin(), d.end(), [](int val) { return val % 2 == 0; }), d.end());
```

这是[18 课时讲过的那个惯用法](../18.STL顺序容器1/vector的增删与remove-erase惯用法.md)的再次应用：`remove`（按值）/`remove_if`（按条件）都只是把要保留的元素往前挪，返回新的逻辑结尾，容器大小不变——必须紧跟一个 `erase(新逻辑结尾, end())` 才能真正把多余的元素删掉。

## 2. accumulate：在 <numeric>，不在 <algorithm>

```cpp
#include <numeric>   // accumulate 单独放在这个头文件里
int sum = std::accumulate(sumv.begin(), sumv.end(), 0);   // 0 是初始值
```

忘记包含 `<numeric>` 会报 `'accumulate' is not a member of 'std'`——这是一个真实容易踩的坑：`accumulate` 虽然也是“泛型算法”的一种，但它被单独放在 `<numeric>` 里，不在常见的 `<algorithm>` 头文件里。

## 3. 初始值的类型决定了累加过程用什么类型计算

```cpp
std::accumulate(sumv.begin(), sumv.end(), 0);      // 用 int 累加
std::accumulate(sumv.begin(), sumv.end(), 0.0);    // 用 double 累加
```

初始值不只是“累加从哪个数开始”，它的**类型**还决定了整个累加过程中间结果用什么类型保存。如果要累加一堆 `double`，初始值却传了整数 `0`，中间的累加结果会被当作 `int` 处理，可能把小数部分截断丢失；正确的做法是传 `0.0`，让累加器也是 `double` 类型。

## 4. accumulate 还可以自定义"累加"的含义

`accumulate` 的第四个参数（可选）可以传一个二元操作，替代默认的 `+`，这样"累加"的含义就不限于求和：

```cpp
int product = std::accumulate(v.begin(), v.end(), 1,
    [](int acc, int val) { return acc * val; });   // 用乘法代替加法，求所有元素的乘积
```

这里把初始值从 `0`（加法的"单位元"）换成了 `1`（乘法的"单位元"）——这正是回到了"初始值的类型和数值都要和实际运算配套"这条规则：加法从 0 开始才不会影响结果，乘法则必须从 1 开始。理解了 `accumulate` 本质上是"用一个二元操作，把整个区间折叠成一个值"，就能看出它和前面各篇讲到的 `for_each`、`transform` 一样，都是"把一段通用的遍历逻辑，和一个可以自由替换的操作结合起来"这个泛型算法设计思路的具体体现——区别只在于 `for_each` 是"对每个元素各自处理一遍"，`transform` 是"把结果写到另一处"，`accumulate` 是"把所有结果折叠成一个最终值"。

## 5. 练习

1. 用 `remove_if` 和 `erase` 配合，从一个 `vector<std::string>` 里删除所有长度小于 3 的字符串。
2. 用 `accumulate` 加自定义操作，求一个 `vector<int>` 里所有元素的最大值（提示：可以传入 `std::max<int>` 作为二元操作，或者自己写一个等效的 lambda），对比这种写法和直接用 `std::max_element` 的区别。

## 6. 小结

1. `remove`/`remove_if` 同样是伪删除，要配合 `erase` 组成 erase-remove 惯用法才能真正删除。
2. `accumulate` 在 `<numeric>` 头文件里，不是 `<algorithm>`，容易漏掉这个 include。
3. `accumulate` 的初始值不只是起点，它的类型还决定了累加过程用什么类型计算，类型选错可能导致结果被截断。
4. `accumulate` 可以传自定义的二元操作替代默认的加法，这正是"用一段通用遍历逻辑配合可替换的操作"这一泛型算法设计思路的体现，用加法求和只是它最常见的一种用法。
