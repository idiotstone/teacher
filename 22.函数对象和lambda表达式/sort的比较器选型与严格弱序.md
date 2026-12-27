
# sort 的比较器选型与严格弱序

一句话：**给 `sort` 这类算法传比较规则，临时的、一次性的规则优先用 lambda，需要跨处复用或者要保存状态的规则优先用命名的函数对象**；不管哪种写法，比较规则都必须满足“严格弱序”——同一个元素跟自己比较必须是假，降序要写 `a > b`，绝不能写成 `a >= b`。

示例源码：[lesson26_functor_lambda.cpp](lesson26_functor_lambda.cpp)（第 5、6 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "22.函数对象和lambda表达式/lesson26_functor_lambda.cpp" -o lesson26_functor_lambda.exe
./lesson26_functor_lambda.exe
```

预期输出（节选第 5、6 段）：
```
== 5. lambdas and functors with sort ==
ascending: 1 2 3 4 5 
lambda descending: 5 4 3 2 1 
greater<int>() descending: 5 4 3 2 1 

== 6. combined case (courseware final example) ==
elements > 10: 15 20 12 
even-first custom sort: 8 20 12 5 15 3 
```

## 1. sort 的第三个参数：lambda 或函数对象都能传

```cpp
std::sort(v.begin(), v.end());                                      // 默认升序
std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });  // lambda：降序
std::sort(v.begin(), v.end(), std::greater<int>());                  // 函数对象对象：降序
```

两种写法效果完全一样——`sort` 只要求第三个参数是“可以用两个元素调用、返回 bool”的东西，lambda 和函数对象都满足这个要求（因为 lambda 本身就是编译器自动生成的函数对象，参见《lambda的语法与三种捕获》）。

## 2. 怎么选：一次性用 lambda，复用/带状态用函数对象

```cpp
// 一次性的排序规则：直接写在调用处，不需要起名字
std::sort(w.begin(), w.end(), [](int a, int b) { return a % 2 < b % 2; });

// 需要在多处复用、或者要保存状态的规则：命名成函数对象
struct GreaterTen {
    bool operator()(int val) const { return val > 10; }
};
GreaterTen filter;
```

示例里“偶数排前面”这条规则只在这一处用一次，直接写成 lambda 内联在调用处最省事；而“判断是否大于 10”这条规则（`GreaterTen`）如果要在代码的好几个地方复用，或者需要保存一些状态（比如累计筛选次数），命名成一个函数对象类型会更清晰。两者不是互斥关系，根据场景混用很常见。

### 2.1 lambda 也能保存状态，但复用能力有限

值得澄清的一个细节是："带状态"不是函数对象独有的能力——lambda 按值捕获加 `mutable` 同样能保存状态，比如 `[count = 0]() mutable { return ++count; }` 每次调用都会递增 `count`。但 lambda 每次写在代码里都是一个独立的匿名类型（哪怕两处的 lambda 写法一模一样，它们在类型系统里也是两个不同的类型），没有办法像命名的函数对象那样，用同一个类型名在代码的不同地方创建多个对象、或者把这个类型作为参数传来传去、写进函数签名里。这正是"需要跨处复用"这个判断标准的真正含义：不是"lambda 不能带状态"，而是"lambda 难以在多处以同一个具名类型被复用"。

## 3. 比较规则必须满足严格弱序

```cpp
[](int a, int b) { return a > b; }     // 正确：a 和 a 比较，a > a 为假
// [](int a, int b) { return a >= b; }   // 错误：a 和 a 比较，a >= a 为真，违反严格弱序
```

这一点和[21 课时关联容器讲过的比较器要求](../21.STL关联容器/自定义比较器与关联容器选型.md)完全一致：同一个元素和自己比较，结果必须是假。`sort` 用的比较规则同样要满足这一点，否则排序算法内部的假设会被破坏，可能导致排序结果错乱，甚至访问越界（具体后果没有标准保证）。

## 4. sort 不保证稳定，需要稳定排序用 stable_sort

```cpp
std::sort(w.begin(), w.end(), [](int a, int b) { return a % 2 < b % 2; });
// 结果里偶数排在前面，但哪个偶数在前、哪个奇数在前，组内的相对顺序不保证和排序前一致
```

示例最后“偶数优先”的排序，`sort` 只保证“偶数整体排在奇数前面”，但**同样是偶数**的那几个元素之间的相对顺序不作承诺（`sort` 不是稳定排序）。如果需要“值相等/优先级相同的元素保持原来的相对顺序”，要用 `std::stable_sort` 而不是 `std::sort`。

`stable_sort` 之所以能保证稳定性，往往需要付出一定的额外代价（某些实现方式在最坏情况下复杂度会比 `sort` 略高，或者需要额外的临时存储空间）——这是"稳定性"这个保证本身的代价，不是语言随意的限制：`sort` 不承诺稳定，给了实现更大的自由度去选择更快的排序算法；需要稳定性时，`stable_sort` 用这部分自由度换取了"相等元素保持原序"这个额外保证。

## 5. 练习

1. 用一组包含相同"排序键"（比如都按奇偶性分组，但组内原始顺序各不相同）的数据，分别用 `std::sort` 和 `std::stable_sort` 排序，对比两次结果里"同组元素的相对顺序"是否一致，验证稳定性的差异。
2. 写一个需要在多处复用的"按绝对值排序"规则，分别尝试用 lambda（在每处都重新写一遍）和命名函数对象（定义一次、多处使用）两种方式实现，体会后者在"避免重复代码"上的优势。

## 6. 小结

1. `sort` 的比较规则参数可以传 lambda 或者函数对象，两者效果等价，按需要选择。
2. 一次性、局部使用的规则优先用 lambda（省去命名）；需要跨处复用的规则优先命名成函数对象——lambda 同样能带状态，但难以用同一个具名类型在多处复用。
3. 比较规则必须满足严格弱序，同一元素和自己比较必须为假，不能用 `>=`/`<=`。
4. `sort` 不保证排序稳定性，需要“相等元素保持原顺序”时要用 `stable_sort`；稳定性保证本身往往伴随着一定的额外代价。
