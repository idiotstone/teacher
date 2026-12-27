# auto 与范围 for

一句话：**`auto` 让编译器根据初始化表达式自动推导变量的类型，省去把迭代器那种又长又复杂的类型名字写出来的麻烦；范围 `for` 有三种写法——值、可写引用（`auto&`）、只读引用（`const auto&`）——分别对应“要不要修改元素”和“要不要避免拷贝”两个考虑。**

示例源码：[lesson23_auto_range.cpp](lesson23_auto_range.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "18.STL顺序容器1/lesson23_auto_range.cpp" -o lesson23_auto_range.exe
./lesson23_auto_range.exe
```

## 1. auto：类型交给编译器推导

```cpp
auto count = 42;                 // 推导为 int
auto price = 9.9;                // 推导为 double
auto name = std::string("Tom");  // 推导为 std::string

std::vector<int>::iterator it1 = vec.begin();  // 完整类型：又长又难记
auto it2 = vec.begin();                         // 让编译器自己写出同样的类型
```

`auto` 最大的价值是在“类型名字很长、但看初始化表达式就知道是什么类型”的场景，比如容器的迭代器类型——`std::vector<int>::iterator` 这种写法又长又容易打错，`auto` 能省掉这个麻烦。

`auto` 的推导规则和《07.函数模板与类型推导》里讲的模板参数推导是同一套机制（`auto x = 表达式;` 可以类比成一次隐含的模板参数推导），所以同样的规律在这里也成立：`auto` 默认推导出的是去掉顶层 `const`/引用之后的"原始类型"，如果需要保留引用或者 const 性质，要显式写成 `const auto&`、`auto&`，而不是指望裸 `auto` 自动帮你保留。

## 2. 范围 for 的三种写法

```cpp
for (int x : scores) lastCopy = x + 100;     // ① 值：x 是元素的副本，修改 x 不影响容器
for (int& x : scores) x += 100;              // ② 引用：直接修改容器里的元素
for (const int& x : scores) total += x;      // ③ 只读引用：既不拷贝也不能改
```

- 写法①拿到的 `x` 是元素的一份拷贝，循环体里改 `x` 不会影响原容器——示例里 `lastCopy = x + 100` 之后，原来的 `scores` 内容没有任何变化。
- 写法②里的 `x` 是元素的引用，`x += 100` 会直接修改容器里的元素——示例运行后 `scores` 真的从 `{1,2,3,4,5}` 变成了 `{101,102,103,104,105}`。
- 写法③只读、不拷贝，适合遍历体积较大的元素（比如自定义的大对象）又不需要修改的场景，比值传递更省一次拷贝。

选择哪种写法，看两个问题：“要不要改元素？”决定选不选引用；“要不要避免拷贝？”决定要不要加 `const`。这和《05.两条性能优化结论》里"只读参数用 const T&，避免多余拷贝"是完全同一条原则在范围 for 这个场景的应用——遍历一个 `std::vector<std::string>` 时，如果不需要修改字符串，写 `for (const std::string& s : names)` 而不是 `for (std::string s : names)`，能避免每次循环都拷贝一份字符串。

## 3. 范围 for 只是 begin()/end() 循环的语法糖

```cpp
for (int x : scores) std::cout << x << ' ';
// 等价于：
for (auto it = scores.begin(); it != scores.end(); ++it) std::cout << *it << ' ';
```

两种写法的输出完全一致——范围 `for` 本质上就是基于 `begin()`/`end()` 的循环，只是语法更简洁。这也意味着：如果在范围 `for` 循环体内部修改了容器的结构（比如插入、删除元素），背后的迭代器一样可能失效，道理和普通的 `begin()`/`end()` 循环完全一样。

## 4. 练习

1. 写一个 `std::vector<std::string>`，分别用值、`const&` 两种写法遍历它并打印内容，说明两种写法在"是否拷贝每个字符串"上的差异。
2. 尝试在一个范围 for 循环体内部对正在遍历的 `vector` 调用 `push_back`，观察（或分析）是否会出现问题，解释原因（提示：这和《19.vector迭代器失效规则》要讲的内容有关）。

## 5. 小结

1. `auto` 根据初始化表达式自动推导类型，常用来简化迭代器这类冗长的类型声明；它的推导规则和函数模板参数推导是同一套机制。
2. 范围 for 按“要不要改元素”选值还是引用，按“要不要避免拷贝”决定加不加 `const`，这和"只读参数用 const T&" 是同一条性能优化原则的延伸。
3. 范围 for 是 `begin()`/`end()` 循环的语法糖，在循环体内修改容器结构同样可能导致迭代器失效。
