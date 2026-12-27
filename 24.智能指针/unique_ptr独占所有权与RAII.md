# unique_ptr 独占所有权与 RAII

一句话：**裸指针最大的问题是“所有权和生命周期责任不清楚”——谁该负责 `delete`、会不会被重复 `delete`、忘记 `delete` 会不会泄漏，全靠程序员自己记住；`unique_ptr` 把“释放资源”这件事绑定到对象的析构函数上（这就是 RAII），而且规定同一份资源同一时刻只能有一个 `unique_ptr` 拥有它——不能拷贝，但可以转移（`std::move`）。**

示例源码：[lesson29_smartptr.cpp](lesson29_smartptr.cpp)（第 1 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "24.智能指针/lesson29_smartptr.cpp" -o lesson29_smartptr.exe
./lesson29_smartptr.exe
```

预期输出（节选第 1 段）：
```
-- 1. unique_ptr --
*p1 = 100
p1 is null after move
raw points to 100
p3 is null after reset
arr: 10 0 30
```

## 1. 裸指针的问题：责任不清楚

用裸指针管理资源，常见的坑有：忘记释放（泄漏）、重复释放（崩溃）、释放后还在用（悬空指针）、多个指针都指向同一资源却没人明确“谁来负责释放”。把指针置成 `nullptr` 只能降低一部分误用概率，解决不了“多个别名、异常路径、责任归属不清”这些根本问题。

## 2. RAII：把释放动作绑定到析构函数

“RAII”（资源获取即初始化）的核心思想是：资源在对象**构造**时获得，在对象**析构**时释放——作用域结束（正常离开或者[16 课时讲过的栈展开](../16.异常处理/栈展开(stack_unwinding).md)）都会自动触发析构，资源也就跟着自动释放，不需要程序员手动记得写 `delete`。`unique_ptr` 正是这个思想的具体实现：构造时接管一块资源，析构时自动释放它。

整门课从第一次讲构造/析构开始，其实一直在为这一刻铺垫：《03.构造函数和析构函数》讲"离开作用域自动析构"，《04.浅拷贝的问题》讲"裸指针成员需要正确的拷贝/析构"，《11.new和delete的两步拆解》讲"delete 本质是析构+归还内存"，《16.栈展开》讲"异常路径上自动对象照样会被析构"——`unique_ptr` 不是什么全新的魔法，而是把这些原则包装进一个"只做一件事：持有并在析构时释放一个资源"的小类里，让使用者不再需要每次都自己手写这套逻辑。

## 3. make_unique：优先用它创建

```cpp
std::unique_ptr<int> p1 = std::make_unique<int>(100);   // C++14 起的标准创建方式
```

优先用 `make_unique<T>(参数...)` 而不是 `std::unique_ptr<T>(new T(参数...))` 这种写法来创建——`make_unique` 把“分配内存”和“构造对象”包装在一起，更安全、也更简洁。

### 3.1 为什么“更安全”：一个具体的异常安全场景

考虑一个函数调用 `f(std::unique_ptr<A>(new A()), std::unique_ptr<B>(new B()));`——C++17 之前，标准并不保证这两个 `new` 表达式和两次 `unique_ptr` 构造之间的执行顺序，理论上可能出现"先 `new A()`、再 `new B()`、然后才依次构造两个 `unique_ptr`"这种顺序。如果 `new B()` 这一步抛出了异常，`new A()` 分配出来的那块内存还**没有**被包装进任何 `unique_ptr`（它还只是一个裸指针的中间结果），这次异常会导致它永远没有机会被释放，造成泄漏。而 `f(std::make_unique<A>(), std::make_unique<B>());` 不存在这个问题——`make_unique<A>()` 这个调用本身就是一个不可分割的整体，分配和包装在同一个函数调用里完成，不会出现"内存已经分配、但还没来得及交给负责任的对象看管"这种中间状态。C++17 起标准收紧了求值顺序的规则，使得即使直接用 `new` 配合 `unique_ptr` 构造也不再有这个具体的泄漏风险，但 `make_unique` 依然是更简洁、更不容易写错的推荐写法。

## 4. 不能拷贝，只能移动

```cpp
// std::unique_ptr<int> p2 = p1;     // 诊断题：拷贝被删除，编译报 "use of deleted function"
std::unique_ptr<int> p3 = std::move(p1);   // 允许：转移所有权给 p3
if (!p1) std::cout << "p1 is null after move\n";   // 移动后，p1 变成一个有效但空的指针
```

`unique_ptr` 的拷贝构造函数、拷贝赋值运算符都被标记为 `= delete`——这正是语言用来强制“同一时刻只能有一个所有者”这条规则的方式。`std::move(p1)` 把 `p1` 持有的所有权**转移**给 `p3`，`p1` 本身变成一个合法但是空的指针（可以判空、可以重新赋值，但不能解引用一个空指针）。

### 4.1 和《10.自定义String类的所有权与资源管理》里 Rule of Three/Five 的呼应

`unique_ptr` 内部的实现，正是《10.自定义 String 类的所有权与资源管理》里提到的 Rule of Five 的教科书级范例：它删除了拷贝构造函数/拷贝赋值运算符（相当于那篇提到的"直接禁止拷贝"这条思路，因为裸指针资源在语义上确实不该被随意复制共享），同时**实现了**移动构造函数和移动赋值运算符（把源对象的裸指针"偷"过来，源对象自己置空）——这正是那篇文章提到的"今天的 String 类只实现了 Rule of Three、没有实现移动语义，是一种简化"所预告的、完整版本该有的样子。学到这里，Rule of Three 到 Rule of Five 的扩展就有了一个具体、每天都在使用的真实案例。

## 5. get()：只借用，不转移所有权

```cpp
int* raw = p3.get();   // 拿到裸指针看一眼，p3 仍然是所有者
```

`get()` 返回底层的裸指针供“临时借用”——拿到的这个裸指针**不**拥有资源的所有权，不应该对它调用 `delete`，也不应该把它重新包装成另一个独立的智能指针（那样会出现两个“所有者”同时想释放同一块内存）。

## 6. reset()：立刻释放，变成空指针

```cpp
p3.reset();   // 立刻释放资源，p3 变为空
if (!p3) std::cout << "p3 is null after reset\n";
```

## 7. 管理数组：unique_ptr<T[]>

```cpp
std::unique_ptr<int[]> arr = std::make_unique<int[]>(3);
arr[0] = 10;
arr[2] = 30;
```

管理动态数组用 `unique_ptr<T[]>`（注意 `[]`），`make_unique<T[]>(n)` 创建一个含 `n` 个元素的数组；这个特化版本支持 `operator[]` 下标访问，析构时会自动调用 `delete[]`（不是 `delete`），配对正确——这正呼应了[11 课时讲过的 new[]/delete 混用问题](../11.运算符重载3/new[]与delete混用为什么是未定义行为.md)：`unique_ptr<T[]>` 这个特化版本的存在，正是为了让编译器能替你自动选对 `delete` 还是 `delete[]`，彻底杜绝这类混用错误。

## 8. 练习

1. 写一个返回 `std::unique_ptr<Widget>` 的工厂函数，内部用 `make_unique` 创建对象，调用方接收返回值后验证所有权正确转移（这正是 NRVO/移动语义配合 unique_ptr 的常见用法）。
2. 尝试把一个 `unique_ptr<int>` 存进 `std::vector<std::unique_ptr<int>>`，用 `push_back(std::move(ptr))` 而不是直接 `push_back(ptr)`，解释为什么必须加 `std::move`。

## 9. 小结

1. 裸指针的核心问题是所有权和生命周期责任不清楚；RAII 把资源释放绑定到对象析构，离开作用域就自动清理，这是本课从一开始就在讲的构造/析构原则的自然延伸。
2. `unique_ptr` 表示独占所有权：优先用 `make_unique` 创建（C++17 前还能避免特定场景下的异常安全风险），不能拷贝（会编译报错），只能用 `std::move` 转移所有权。
3. `unique_ptr` 禁用拷贝、实现移动的设计，正是 Rule of Five 在资源管理类上的典型范例。
4. `get()` 只是借用裸指针看一眼，不转移所有权；`reset()` 立刻释放资源并置空。
5. 管理动态数组用 `unique_ptr<T[]>`，它会自动调用正确配对的 `delete[]`，从根源上避免 new[]/delete 混用的坑。
