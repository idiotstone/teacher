# new 的分类

一句话：**new 表达式按“内存从哪来、失败怎么办”分为三种：普通 new、nothrow new、定位 new（placement new）。** 另外还有一种变化：创建常量对象的 const new。

示例源码：[new_kinds.cpp](new_kinds.cpp)。

```bash
g++ new_kinds.cpp -o new_kinds
./new_kinds
```

预期输出：

```
--- 1. plain new ---
Foo(1)
~Foo
caught std::bad_alloc
--- 2. nothrow new ---
returned nullptr
--- 3. placement new ---
Foo(7)
same address: yes
~Foo
--- 4. const new ---
Foo(9)
~Foo
*ci = 10
```

## 1. 为什么要分这几种 new

`new` 其实做了两件事：**分配内存**，再**构造对象**。不同场景对这两步的要求不一样，所以有了不同的写法。

| 种类 | 解决的问题 |
| --- | --- |
| 普通 new | 大多数情况的默认选择。构造函数没有返回值，没法用返回码报错，所以分配失败时抛出 `std::bad_alloc`，调用方不用每次都检查返回值。 |
| nothrow new | 有些环境不能用异常，比如嵌入式、内核代码、禁用异常的项目；或者分配失败是可预期、可恢复的。这时让它返回 `nullptr`，写法接近 C 的 `malloc`。 |
| 定位 new（placement new） | 把“分配”和“构造”拆开。内存已经由别处准备好了，只想在指定地址上创建对象，比如内存池、`std::vector` 预留空间后逐个构造元素、共享内存、固定的硬件地址。它不分配内存，所以不涉及分配失败。 |

这三种是按“内存从哪来、失败了怎么办”来区分的。

const new 不在这个维度上：它没有改变内存来源和失败方式，只是创建的对象类型带了 `const`，也不是新的运算符，实际很少单独用到。

## 2. 总览

| 种类 | 写法 | 内存来源 | 失败时 | 释放方式 |
| --- | --- | --- | --- | --- |
| 普通 new | `new T` / `new T(args)` | 堆，由 `operator new` 分配 | 抛出 `std::bad_alloc` | `delete p` |
| nothrow new | `new (std::nothrow) T` | 堆，由 `operator new` 分配 | 返回 `nullptr` | `delete p` |
| 定位 new（placement new） | `new (ptr) T(args)` | 你提供的现成内存，不分配 | 不涉及分配 | 显式调用析构函数 `p->~T()` |
| const new（常量对象） | `new const T(args)` | 堆 | 同普通 new | `delete p` |

三种写法的区别在于 `new` 后面括号里的参数，它们会被原样传给对应的 `operator new` 重载。`(std::nothrow)` 对应 `operator new(size_t, const std::nothrow_t &)`，`(ptr)` 对应 `operator new(size_t, void *)`。

## 3. 普通 new

```cpp
Foo *p = new Foo(1);    // 分配内存 + 调用构造函数
delete p;               // 调用析构函数 + 释放内存
```

失败时抛出 `std::bad_alloc`，不会返回空指针，需要用 `try/catch` 处理：

```cpp
try {
    char *big = new char[huge];
} catch (const std::bad_alloc &) {
    // 处理失败
}
```

示例里 `huge` 是 `size_t` 能表示的最大值，任何机器都分配不出来，所以输出 `caught std::bad_alloc`。

## 4. nothrow new

```cpp
char *q = new (std::nothrow) char[huge];
if (q == nullptr) {
    // 处理失败
}
```

- 失败时返回 `nullptr`，不抛异常，写法接近 C 的 `malloc`。
- 需要包含 `<new>`。
- 注意：只有分配失败返回 `nullptr`。如果构造函数自己抛异常，异常仍然会传出来。

## 5. 定位 new（placement new）

```cpp
alignas(Foo) unsigned char buf[sizeof(Foo)];   // 现成的内存
Foo *r = new (buf) Foo(7);                     // 只构造，不分配
r->~Foo();                                     // 显式调用析构函数
```

- **不分配内存**，只在你给的地址上构造对象。示例输出 `same address: yes`，说明对象就在 `buf` 上。
- 需要包含 `<new>`。
- 内存要大小足够、对齐正确，所以示例用了 `alignas(Foo)`。
- **不能 `delete r`**：内存不是 `new` 分配的，`delete` 会去释放不属于堆的地址，出问题。要手动写 `r->~Foo()` 调用析构函数，内存由原来的主人负责回收。
- 典型用途：内存池、容器内部（`std::vector` 预留空间后再逐个构造元素）、把对象放到指定的内存位置。

## 6. const new（常量对象）

```cpp
const Foo *c = new const Foo(9);       // 在堆上创建常量对象
delete c;                              // 指向 const 的指针可以直接 delete

const int *ci = new const int(10);     // 常量对象必须初始化
```

- 它不是新的运算符，只是 `new` 的类型带了 `const`，创建出来的对象不能再修改。
- **必须有初始值**：`new const int(10)` 可以，`new const int` 编译报错，因为常量对象创建后无法再赋值。
- 返回类型是 `const T *`，不能用 `T *` 接收。`*ci = 20;` 也会编译报错。
- 释放时直接 `delete c`，不需要先去掉 `const`。
- 它可以和其他形式组合，比如 `new (std::nothrow) const int(10)`。

## 7. 怎么选

| 场景 | 选择 |
| --- | --- |
| 一般情况，接受用异常处理失败 | 普通 new |
| 不想用异常，或者项目禁用异常 | nothrow new |
| 内存已经准备好，只想在上面创建对象 | 定位 new（placement new） |

## 8. 小结

1. 三种 new 的区别在内存来源和失败方式：普通 new 失败抛异常，nothrow new 失败返回 `nullptr`，placement new 不分配内存。
2. 前两种用 `delete` / `delete[]` 释放；placement new 只能显式调用析构函数，不能 `delete`。
3. 实际项目里更推荐智能指针和容器，placement new 主要出现在底层库中。
