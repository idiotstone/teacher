# 什么是 inline

`inline` 是函数声明前的关键字，C 和 C++ 都有。它有两层含义：

1. **建议编译器内联**：把函数体直接展开到调用处，省掉一次函数调用的开销。
2. **改变链接规则**：这是现在更重要的作用，C 和 C++ 在这一点上的规则不同。

## 内联展开

```cpp
inline int twice(int x) { return x * 2; }

int y = twice(3);    // 编译器可能直接生成 int y = 3 * 2;，不产生调用
```

- 这只是建议，编译器可以不内联。函数体复杂、递归、取了函数地址等情况，通常不会内联。
- 没写 `inline` 的函数，编译器开了优化后也可能内联。
- 和宏相比，`inline` 函数有类型检查，参数只会求值一次，调试时也更容易。

## C++：inline 允许在多个源文件里重复定义

C++ 默认一个函数只能定义一次（单一定义规则）。加了 `inline` 后，可以在每个用到它的源文件里都写一份完全相同的定义。

所以把函数定义写在头文件里时，要加 `inline`。头文件会被多个 `.cpp` 包含，每个 `.cpp` 里都会出现一份定义。

示例源码：`inline_odr.h`、`inline_odr_a.cpp`、`inline_odr_b.cpp`、`inline_odr_main.cpp`。头文件里有 `twice` 的定义，`inline_odr_a.cpp` 和 `inline_odr_b.cpp` 都包含它，于是程序里有两份定义。用宏 `USE_NO_INLINE` 开关有没有 `inline`。

### 编译命令

正常版本，函数带 `inline`，可以链接，输出 `a_call(3) = 6` 和 `b_call(4) = 8`：

```bash
g++ inline_odr_main.cpp inline_odr_a.cpp inline_odr_b.cpp -o inline_odr_demo
./inline_odr_demo
```

错误版本，函数不带 `inline`，链接失败：

```bash
g++ -DUSE_NO_INLINE inline_odr_main.cpp inline_odr_a.cpp inline_odr_b.cpp -o inline_odr_demo
```

### 预期结果

错误版本每个文件都能单独编译通过，到链接这一步才失败，不会生成可执行文件。GCC 的报错大致如下，措辞随版本略有不同：

```
multiple definition of `twice(int)'
```

两个目标文件里各有一份外部定义，链接器不知道该用哪一份，所以报重复定义。带了 `inline` 后，这样的重复定义是允许的，链接器会合并成一份。

## C99：头文件里的 inline 只是内联定义

在 C99 里，头文件中写 `inline int f(){...}`，这只是一份“内联定义”，它不提供可供链接的外部定义。

编译器选择内联时没有问题。一旦它决定不内联，就会生成一次对 `f` 的普通调用，链接器要找 `f` 的外部定义，找不到就报错。

示例源码：`inline_c.h`、`inline_c_main.c`、`inline_c_def.c`。

### 编译命令

验证时一律加 `-O0`。开了 `-O2` 后编译器可能把调用内联掉，链接就不会报错，但这不说明提供了外部定义，会掩盖问题。

第一步，只编译 `inline_c_main.c`，看符号：

```bash
gcc -std=c99 -O0 -c inline_c_main.c -o inline_c_main.o
nm inline_c_main.o | grep twice
```

预期看到 `U twice`，`U` 表示只是引用，没有定义。

第二步，只用这一个文件链接，失败：

```bash
gcc -std=c99 -O0 inline_c_main.c -o inline_c_demo
```

预期报错大致是 ``undefined reference to `twice'``。头文件里明明有函数体，但它只是内联定义，链接器看不到外部定义。

第三步，用 `inline_c_def.c` 提供外部定义，先看符号：

```bash
gcc -std=c99 -O0 -c inline_c_def.c -o inline_c_def.o
nm inline_c_def.o | grep twice
```

预期看到 `T twice`，`T` 表示在代码段里有定义。这个文件只比头文件多了一行：

```c
extern inline int twice(int x);
```

带 `extern` 的声明把内联定义变成了外部定义。

第四步，两个文件一起链接，成功：

```bash
gcc -std=c99 -O0 inline_c_main.c inline_c_def.c -o inline_c_demo
./inline_c_demo
```

预期输出 `twice(3) = 6`。

### 实际写 C 代码时怎么办

最省事的写法是 `static inline`：

```c
static inline int twice(int x) { return x * 2; }
```

每个源文件各有一份私有副本，不涉及外部定义，写在头文件里就能用。

## 小结

| 方面 | C++ | C99 |
| --- | --- | --- |
| 头文件里写 `inline` 函数 | 可以，直接用 | 只是内联定义，不提供外部定义 |
| 多个源文件各有一份定义 | 允许，链接器合并 | 不产生外部符号，所以不冲突 |
| 编译器没有内联时 | 链接到合并后的那一份 | 需要有一个文件提供外部定义，否则 `undefined reference` |
| 不加 `inline`，定义写在头文件里 | `multiple definition` | `multiple definition` |
| 常见写法 | `inline` | `static inline` |

注意不要用 `-std=gnu89`，它的 `inline` 语义和 C99 正好相反。GCC 默认是较新的 GNU C 标准，用的是 C99 的语义，上面的命令显式加了 `-std=c99`。
