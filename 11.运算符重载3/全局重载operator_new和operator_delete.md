
# 全局重载 operator new 和 operator delete

一句话：**`operator new`/`operator new[]`/`operator delete`/`operator delete[]` 本质是普通函数，可以被全局替换；替换之后，程序里所有的 `new`/`delete` 都会走你自己写的版本**——但要抄对几个容易出错的细节，否则要么递归炸栈，要么有一部分 new/delete 偷偷走回了标准库默认版本。

示例源码：[lesson14_opnew.cpp](lesson14_opnew.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "11.运算符重载3/lesson14_opnew.cpp" -o lesson14_opnew.exe
./lesson14_opnew.exe 2>&1
```

预期输出（前三段）：
```
-- new int / delete --
call operator new,   size = 4
*p = 42
call sized operator delete, size = 4
-- new int[20] / delete[] --
call operator new[], size = 80
20 * sizeof(int) = 80, request matches: no cookie
call operator delete[]
-- new Test / delete --
call operator new,   size = 4
  Test ctor, value = 7
  Test dtor
call sized operator delete, size = 4
```

## 1. 四个要替换的函数

```cpp
void* operator new(std::size_t size);
void* operator new[](std::size_t size);
void operator delete(void* ptr) noexcept;
void operator delete[](void* ptr) noexcept;
```

单元素一对（`new`/`delete`），数组一对（`new[]`/`delete[]`），替换的时候底层仍然用 `malloc`/`free` 实际申请和归还内存——我们只是在中间加了一层“打日志”的观察点。

## 2. 容易写错的四个细节

**① 分配失败要抛标准写法的 bad_alloc：**

```cpp
throw std::bad_alloc{};        // 正确：直接抛一个临时对象（需要 #include <new>）
// throw new bad_alloc();      // 错误：用 new 去造异常对象
```

如果写成 `throw new bad_alloc();`，这个异常对象本身也分配在堆上，而且没人负责释放它；更麻烦的是，这次 `new` 又会调用到我们自己刚刚替换的 `operator new`——如果这时候内存还是不够，就会不断递归调用自己，而不是正常地把异常抛出去。

**② operator delete 要带 noexcept：**

```cpp
void operator delete(void* ptr) noexcept { std::free(ptr); }
```

C++11 起标准规定 `operator delete` 的声明带 `noexcept`；替换版本要保持这个约定一致。

**③ 还要补上 C++14 起“带长度”的版本：**

```cpp
void operator delete(void* ptr, std::size_t size) noexcept { ... }      // 带长度
void operator delete[](void* ptr, std::size_t size) noexcept { ... }    // 带长度
```

`delete` 表达式在编译期知道要删除的类型，有时候会把 `sizeof` 一并传给 `operator delete`，调用的是“带长度”的那个重载版本（具体选哪个版本由编译器决定，两种场景都可能出现，看实际输出里的 `delete` 日志是不是带 `sized` 前缀）。如果只替换了不带长度的版本，另一条路径会悄悄落回标准库默认实现，不会打印我们的日志，容易让人误以为“替换没生效”。

**④ 打日志不要用 cout，改用 fprintf(stderr)：**

```cpp
std::fprintf(stderr, "call operator new,   size = %zu\n", size);   // 不用 std::cout
```

`operator new`/`operator delete` 是整个程序内存分配的底层入口；如果在里面用 `std::cout` 打印，而 `cout` 自己的实现又恰好需要分配内存，就会再绕回我们替换的 `operator new`，造成递归。`fprintf` 走的是不经过 C++ 堆分配的路径，更适合在这种“底层拦截点”里使用。

## 3. 全局替换之外：只替换某一个类的 new/delete

除了像本课这样全局替换、影响程序里**所有**类型的 `new`/`delete`，C++ 还允许单独为某一个类重载它自己的 `operator new`/`operator delete`（写成这个类的成员函数）：

```cpp
class Widget {
public:
    static void* operator new(std::size_t size) { /* 自定义分配逻辑 */ return ::operator new(size); }
    static void operator delete(void* ptr) noexcept { ::operator delete(ptr); }
};

Widget* w = new Widget();   // 优先匹配 Widget 自己的 operator new，而不是全局版本
```

这类成员版本的 `operator new`/`operator delete` 自动是 `static` 的（即使不写 `static` 关键字，编译器也会按静态成员处理），因为调用它的时候对象还不存在（`new` 的第一步，内存都还没分配），不可能有 `this` 指针。只替换某个类自己的版本，影响范围被限制在这一个类型上，不会波及程序里其它所有的 `new`/`delete`，这比全局替换更安全、也更常用。

## 4. 为什么工程中真的会去重载 operator new

这不只是一个语法练习，实际工程里重载 `operator new`/`operator delete` 通常是为了下面几类目标：

- **内存池 / 对象池**：某个类型的对象会被频繁地创建和销毁（比如游戏里的粒子、网络库里的小数据包），自己维护一块预先分配好的内存池，`operator new` 直接从池子里取、`operator delete` 放回池子，比每次都找操作系统 `malloc`/`free` 快得多。
- **内存泄漏/越界检测工具**：在分配的内存前后多加一些"哨兵"字节，释放时检查这些字节有没有被覆盖，帮助定位越界写入；或者记录每一次分配的调用栈，程序退出时报告哪些内存从未被释放。
- **对齐要求特殊的分配**：某些硬件或算法要求数据按特定字节数对齐，标准的 `operator new` 不一定满足，自定义版本可以保证这一点。

本课演示聚焦在"全局替换 + 打印日志观察两步拆解"这一个教学目的上，没有实现真正的内存池；但理解了全局替换的写法和细节，再去看内存池这类真实应用就容易多了——它们都是在"要不要用标准的 `malloc`/`free`"这一步做文章，不涉及"构造/析构"那一步。

## 5. 练习

1. 把本课演示代码里的全局替换改成只针对某一个类 `Widget` 的成员版本 `operator new`/`operator delete`，验证对别的类型（比如 `int`）的 `new`/`delete` 是否还会打印日志（应该不会，因为只替换了 `Widget` 自己的版本）。
2. 解释：为什么类自己的 `operator new` 即使不显式写 `static`，也一定是静态成员？

## 6. 小结

1. `operator new`/`new[]`/`delete`/`delete[]` 是普通函数，全局替换后程序里所有 `new`/`delete` 都会经过它们。
2. 分配失败要 `throw std::bad_alloc{};`，不要 `throw new bad_alloc();`（会递归、会泄漏）。
3. `operator delete` 系列要带 `noexcept`，并且要同时替换“带长度”和“不带长度”两个版本，否则有一条路径会悄悄落回默认实现。
4. 在这类底层拦截函数里打日志，用 `fprintf(stderr, ...)` 而不是 `std::cout`，避免递归调用自己。
5. 除了全局替换，也可以只给某个类重载它自己的 `operator new`/`operator delete`（自动是静态成员），影响范围更小；工程中常见的用途是内存池和调试工具。
