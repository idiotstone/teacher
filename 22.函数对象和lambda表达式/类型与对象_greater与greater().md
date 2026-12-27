
# 类型与对象：greater<int> 与 greater<int>()

一句话：**`std::greater<int>` 是一个类型（一个函数对象类），`std::greater<int>()` 是用这个类型构造出来的一个临时对象**——容器的模板参数位置（比如 `set<int, Comp>` 里的 `Comp`）要填**类型**，而算法的参数位置（比如 `sort` 的第三个参数）要填**对象**，两者语法长得像，但意义完全不同，不能弄混。

示例源码：[lesson26_functor_lambda.cpp](lesson26_functor_lambda.cpp)（第 2 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "22.函数对象和lambda表达式/lesson26_functor_lambda.cpp" -o lesson26_functor_lambda.exe
./lesson26_functor_lambda.exe
```

预期输出（节选第 2 段）：
```
== 2. functors as template arguments ==
set<int, DescSort>: 5 4 3 2 1 
set<int, greater<int>>: 5 4 3 2 1 
```

## 1. 容器模板参数要填类型

```cpp
struct DescSort {
    bool operator()(int a, int b) const { return a > b; }
};

std::set<int, DescSort> s1 = {1, 3, 2, 5, 4};        // DescSort 是类型
std::set<int, std::greater<int>> s2 = {1, 3, 2, 5, 4};  // greater<int> 也是类型
```

`std::set<T, Compare>` 里的 `Compare` 位置要求是一个**类型**——`DescSort` 是自己手写的函数对象类型，`std::greater<int>` 是标准库 `<functional>` 里预定义好的、现成的函数对象类型，两者用法一致。`set` 在需要比较两个元素时，会在内部构造一个这个类型的对象并调用它。

## 2. 算法参数要填对象

```cpp
std::sort(v.begin(), v.end(), std::greater<int>());   // greater<int>() 是一个临时对象
```

`sort` 的第三个参数位置期望收到一个**可调用对象**——`std::greater<int>()` 这个写法是“用 `greater<int>` 这个类型，调用它的默认构造函数，构造出一个临时对象”，传进去的是这个**对象**，不是类型本身。算法不需要在模板参数里声明比较器的类型（会从传入的对象自动推导），这是和容器的关键区别。

## 3. 为什么会有这种差异：模板实例化时机不同

容器和算法对"比较规则"的要求之所以不一样，根源在于两者都是模板，但**实例化成具体类型的时机不同**。`std::set<T, Compare>` 本身是一个类模板，`Compare` 是它的一个模板参数——类模板必须先确定全部模板参数（包括 `Compare` 具体是哪个类型）才能实例化出一个具体的类型，这个具体类型会把比较器的**类型**永久地"刻"进自己的类型定义里（`std::set<int, DescSort>` 和 `std::set<int, std::greater<int>>` 是两个完全不同的类型，哪怕它们装的都是 `int`），这是容器为什么必须在模板参数里显式写明比较器**类型**的原因。而 `std::sort` 是一个函数模板，函数模板参数通常是靠实参自动推导出来的（参见《07.函数模板与类型推导》），`sort` 不需要把比较器的类型提前"刻"进什么地方，只需要在调用的那一刻拿到一个具体的**对象**，通过这个对象的类型就能自动推导出需要的模板参数——这正是算法的比较器参数直接填对象、不需要你操心类型声明的原因。

## 4. 两者的对照

| | 容器模板参数 | 算法函数参数 |
| --- | --- | --- |
| 期望的东西 | 类型 | 对象 |
| 写法 | `std::greater<int>` | `std::greater<int>()` |
| 推导方式 | 显式写在尖括号里 | 从实参自动推导 |

## 5. 练习

1. 尝试把 `std::sort(v.begin(), v.end(), std::greater<int>());` 误写成 `std::sort(v.begin(), v.end(), std::greater<int>);`（漏掉了括号，传的是类型名而不是对象），观察编译器报出的错误信息，理解这个错误的本质。
2. 尝试把 `std::set<int, std::greater<int>()> s;`（在模板参数位置误加了括号）写出来，观察编译器的报错，并说明为什么模板参数位置不能写一个"构造对象"的表达式。

## 6. 小结

1. `std::greater<int>` 是一个类型（函数对象类），`std::greater<int>()` 是用它构造出来的一个临时对象，两者意义不同。
2. 容器的比较器模板参数位置要填类型；算法（如 `sort`）的比较器参数位置要填对象。
3. 这个差异源于容器是类模板（必须先确定全部模板参数类型才能实例化）、算法是函数模板（可以从实参自动推导模板参数），两种模板对"比较规则该以什么形式提供"的要求因此不同。
4. 自己手写的函数对象类型（比如 `DescSort`）和标准库预定义的（比如 `greater<int>`）用法完全一致。
