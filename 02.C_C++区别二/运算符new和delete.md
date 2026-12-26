# 运算符 new 和 delete

一句话：**`new` 和 `delete` 是 C++ 的运算符（关键字），不是函数。** 它们和 `+`、`sizeof` 一样由编译器直接处理，而 C 里的 `malloc`、`free` 是库函数。

## 1. 它们做什么

```cpp
Foo *p = new Foo;   // 申请内存 + 调用构造函数
delete p;           // 调用析构函数 + 释放内存
```

| 表达式 | 实际步骤 |
| --- | --- |
| `new Foo` | 1. 调用函数 `operator new` 分配原始内存<br>2. 在这块内存上调用 `Foo` 的构造函数<br>3. 返回 `Foo *` |
| `delete p` | 1. 调用 `Foo` 的析构函数<br>2. 调用函数 `operator delete` 释放内存 |

注意区分两个名字：

- **new 表达式**（`new Foo`）：运算符，做“分配 + 构造”两件事。
- **`operator new`**：一个真正的函数，只负责分配原始内存，可以重载。

## 2. 示例源码

示例源码：[new_delete_operator.cpp](new_delete_operator.cpp)。`Foo` 重载了 `operator new` 和 `operator delete`，并在构造、析构和这两个函数里打印信息，用来观察执行顺序。

```bash
g++ new_delete_operator.cpp -o new_delete_operator
./new_delete_operator
```

预期输出（`size` 是 `sizeof(Foo)`，常见平台上是 4）：

```
--- new expression ---
Foo::operator new, size=4
Foo::Foo
--- delete expression ---
Foo::~Foo
Foo::operator delete
--- call the function operator new directly ---
Foo::operator new, size=4
(no constructor was called)
Foo::operator delete
```

## 3. 怎么证明它是运算符，不是函数

**证据 1：`new Foo` 一行触发了两个动作。** 输出里 `Foo::operator new` 在前，`Foo::Foo` 在后。函数调用只会执行函数体，不会自己再去调用构造函数。这个“分配 + 构造”的组合是语言规则，由编译器生成代码。`delete` 同理，先 `Foo::~Foo` 再 `Foo::operator delete`。

**证据 2：真正的函数 `operator new` 只分配内存。** 示例最后一段直接写 `Foo::operator new(sizeof(Foo))`，输出里只有分配信息，没有 `Foo::Foo`。对比之下，`new Foo` 多出来的构造动作，说明 new 表达式不是单纯的函数调用。

**证据 3：不能当函数使用。** `new` 是关键字，没有地址，不能取地址，也不能赋给函数指针。编译下面这条命令，预期编译失败：

```bash
g++ -DUSE_NEW_AS_FUNCTION new_delete_operator.cpp -o new_delete_operator
```

这条命令打开了源码里的 `auto addr = &new;`。而 `malloc` 是函数，`&malloc` 是合法的。

**证据 4：不需要头文件，也不需要强转和算大小。**

- `malloc` 要包含 `<cstdlib>` 或 `<stdlib.h>`；`new` 是语言本身的一部分，不依赖头文件（只有 placement new 需要 `<new>`）。
- `new Foo` 自动按类型算出大小，返回 `Foo *`；`malloc` 要自己写 `sizeof`，返回 `void *`，C++ 里还要强转。

## 4. 和 malloc / free 对比

| 方面 | `new` / `delete` | `malloc` / `free` |
| --- | --- | --- |
| 本质 | 运算符（关键字） | 库函数 |
| 需要头文件 | 否 | 是 |
| 大小 | 编译器按类型自动计算 | 手动写 `sizeof` |
| 返回类型 | 带类型的指针 `Foo *` | `void *`，C++ 中需强转 |
| 构造 / 析构 | 自动调用 | 不调用 |
| 失败时 | 默认抛出 `std::bad_alloc` | 返回 `NULL` |
| 可否重载 | 可以重载 `operator new` / `operator delete` | 不可以 |

配对使用：`new` 配 `delete`，`new[]` 配 `delete[]`，`malloc` 配 `free`，不要混用。

## 5. 小结

1. `new` / `delete` 是运算符，由编译器负责“内存 + 对象生命周期”两件事。
2. 底层的 `operator new` / `operator delete` 才是函数，只管原始内存，可以重载。
3. 对类对象必须用 `new` / `delete`，这样构造函数和析构函数才会被调用。
