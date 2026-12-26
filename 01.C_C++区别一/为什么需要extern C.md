# 为什么需要 extern "C"

结论：C 和 C++ 编译器给同一个函数起的符号名不一样，链接器按符号名找函数，名字对不上就链接失败。`extern "C"` 的作用是让 C++ 编译器对这个函数使用 C 的符号名，不做名字修饰。

示例源码：`mylib.h`、`mylib.c`、`extern_c_main.cpp`，用宏 `USE_NO_EXTERN_C` 开关正确写法和错误写法。

## 名字修饰回顾

C++ 支持函数重载，所以编译器把参数类型编码进符号名里，这叫名字修饰：

| 编译器 | 函数 `int add(int, int)` 的符号名（GCC） |
| --- | --- |
| C 编译器 | `add` |
| C++ 编译器 | `_Z3addii` |

C 没有重载，符号名就是函数名本身。

## 不加 extern "C" 会出什么问题

C 库用 C 编译器编译，目标文件里的符号是 `add`：

```c
// mylib.c
int add(int a, int b) { return a + b; }
```

C++ 代码直接声明并调用：

```cpp
int add(int a, int b);     // 被当作 C++ 函数

int main() { return add(1, 2); }
```

编译 `main.cpp` 时，C++ 编译器对 `add` 做名字修饰，生成对 `_Z3addii` 的引用。链接时库里只有 `add`，找不到 `_Z3addii`，报 `undefined reference`。

## extern "C" 的作用

```cpp
extern "C" int add(int a, int b);
```

它告诉 C++ 编译器：这个函数按 C 的规则处理，不做名字修饰，符号名就是 `add`。调用处生成对 `add` 的引用，链接就能对上。

反方向也一样：要让 C 代码调用 C++ 写的函数，C++ 这边的定义也要加 `extern "C"`，否则符号名是 `_Z3addii`，C 代码找的是 `add`。

## 头文件的惯用写法

同一份头文件要同时给 C 和 C++ 用，通常这样写（见 `mylib.h`）：

```c
#ifdef __cplusplus
extern "C" {
#endif

int add(int a, int b);

#ifdef __cplusplus
}
#endif
```

C 编译器不认识 `extern "C"`，所以用 `__cplusplus` 判断，只有 C++ 编译器才看到它。

## 编译命令

先用 C 编译器把库编译成目标文件，并查看符号名：

```bash
gcc -c mylib.c -o mylib.o
nm mylib.o
```

预期能看到符号 `add`，不是 `_Z3addii`。

正常版本，加了 `extern "C"`，可以链接，输出 `add(1, 2) = 3`：

```bash
g++ extern_c_main.cpp mylib.o -o extern_c_demo
```

错误版本，没有 `extern "C"`，链接报错：

```bash
g++ -DUSE_NO_EXTERN_C extern_c_main.cpp mylib.o -o extern_c_demo
```

## 预期结果

错误版本编译通过，但链接失败，不会生成可执行文件。GCC 的报错大致如下，措辞随版本略有不同：

```
undefined reference to `add(int, int)'
```

报错里显示的 `add(int, int)` 是链接器把 `_Z3addii` 还原后的写法，说明 C++ 代码找的是修饰后的名字。

想确认的话，查看没有 `extern "C"` 的 C++ 目标文件，里面是对 `_Z3addii` 的未定义引用：

```bash
g++ -DUSE_NO_EXTERN_C -c extern_c_main.cpp -o extern_c_main.o
nm extern_c_main.o
```

## 和重载的关系

`extern "C"` 关掉了名字修饰，同名的两个 `extern "C"` 函数符号名相同，所以不能重载。
