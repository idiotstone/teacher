# C 语言和 C++ 中 const 的区别

两种语言里 `const` 都表示“不能通过这个名字修改”，但含义和限制的严格程度不同。简单说：

- **C 的 `const`**：只读变量，本质上还是一个变量。
- **C++ 的 `const`**：在初始化值是常量时，可以当作真正的编译期常量使用，规则也比 C 严格。

下面三个区别各有一组示例。示例源码是同一份 `.c` 文件，既用 `gcc` 按 C 编译，也用 `g++ -x c++` 按 C++ 编译，方便对比。`-x c++` 的意思是不管后缀，一律按 C++ 处理。

## 1. 能否当作常量表达式

```c
const int N = 2;
int a[N] = {3};

switch (x) {
case N:       // C++：可以。C：报错
    ...
}
```

- **C++**：`const int N = 2;` 的初始值是常量，`N` 本身就是常量表达式，可以用在 `case` 标号、数组长度、模板参数等必须是常量的地方。
- **C**：`N` 只是一个只读变量，不是常量表达式，用在 `case` 标号里报错。

示例源码：`const_expr.c`。

```bash
gcc const_expr.c -o const_expr
g++ -x c++ const_expr.c -o const_expr
./const_expr
```

- 第一条按 C 编译，预期失败，GCC 的报错大致是 `case label does not reduce to an integer constant`。
- 第二条按 C++ 编译，预期成功，运行输出 `x equals N`。

数组长度也是同样的道理，但 C 的表现有点特殊：函数里写 `int arr[N];`，C99 会把它当作变长数组，不报错，只是数组变成了运行时确定长度；而在文件作用域或 `static` 数组里，用 `const` 变量做长度，C 编译器通常报错或警告，具体看编译器版本。要在 C 里得到真正的常量，通常用 `#define` 或 `enum`。

## 2. 全局 const 的链接属性

- **C**：全局 `const` 变量默认是外部链接，别的文件用 `extern const int limit;` 就能引用。
- **C++**：全局 `const` 变量默认是内部链接，相当于加了 `static`，只在本文件可见。别的文件引用不到，链接时报 `undefined reference`。

示例源码：`const_link_def.c`（定义 `const int limit = 100;`）和 `const_link_main.c`（用 `extern const int limit;` 引用）。

```bash
gcc const_link_main.c const_link_def.c -o const_link_demo
g++ -x c++ const_link_main.c const_link_def.c -o const_link_demo
g++ -x c++ -DUSE_EXTERN_CONST const_link_main.c const_link_def.c -o const_link_demo
```

- 第一条按 C 编译，预期链接成功，输出 `limit = 100`。
- 第二条按 C++ 编译，预期链接失败，报错大致是 ``undefined reference to `limit'``。
- 第三条按 C++ 编译，并让定义写成 `extern const int limit = 100;`，预期链接成功，输出 `limit = 100`。

想直接看符号，可以只编译不链接，再用 `nm` 查看：

```bash
gcc -c const_link_def.c -o const_link_def_c.o
nm const_link_def_c.o | grep limit
g++ -x c++ -c const_link_def.c -o const_link_def_cpp.o
nm const_link_def_cpp.o | grep limit
```

预期 C 版本是大写的 `R limit`，表示全局符号；C++ 版本是小写的 `r limit`，表示只在本文件可见。

## 3. 指向 const 的指针转成普通指针

```c
const int c = 10;
int *p = &c;      // C：只有警告。C++：报错
```

- **C**：`const int *` 转成 `int *` 只给警告，const 就这样被悄悄去掉了。
- **C++**：这是编译错误，必须用 `const int *p = &c;`，或者显式 `const_cast`。

不管哪种语言，通过去掉 const 的指针去修改本来是 const 的对象，都是未定义行为。

示例源码：`const_ptr.c`。

```bash
gcc const_ptr.c -o const_ptr
g++ -x c++ const_ptr.c -o const_ptr
```

- 第一条按 C 编译，预期有警告，大致是 `initialization discards 'const' qualifier from pointer target type`，但能生成可执行文件，输出 `*p = 10`。
- 第二条按 C++ 编译，预期失败，报错大致是 `invalid conversion from 'const int*' to 'int*'`。

## 小结

| 方面 | C | C++ |
| --- | --- | --- |
| 初始值是常量的 `const` 变量能否当常量表达式（如 `case` 标号） | 不能，只是只读变量 | 能 |
| 全局 `const` 的默认链接属性 | 外部链接 | 内部链接，相当于 `static` |
| 让 C++ 的全局 `const` 被别的文件引用 | - | 定义处写 `extern const` |
| `const int *` 转成 `int *` | 警告 | 错误 |
