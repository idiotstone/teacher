# 为什么 C 语言不能有函数默认值

示例源码：`default_arg.c`。函数参数写成 `int b = 10`（带默认值），C 编译器会直接报错。源码里用宏定义开关各种写法，不用改代码逻辑，只需要打开或关闭宏。

## 宏开关说明

| 宏 | 作用 |
| --- | --- |
| `USE_DEFAULT_ARG` | 启用带默认值的 `add(int a, int b = 10)`，C 编译器报错 |
| `USE_ALT_MACRO` | 替代做法：宏补上默认实参 |

源码里这些 `#define` 默认都是注释状态，可以取消注释，也可以在编译命令里用 `-D` 打开。如果同时打开了 `USE_DEFAULT_ARG`，以它为准。

## 编译命令

正常版本（不带默认值，调用时传全部参数），可以编译，输出 `11`：

```bash
gcc default_arg.c -o default_arg
```

带默认值的版本，编译报错：

```bash
gcc -DUSE_DEFAULT_ARG default_arg.c -o default_arg
```

宏替代做法，可以编译，输出 `11`：

```bash
gcc -DUSE_ALT_MACRO default_arg.c -o default_arg
```

也可以使用 clang，或者显式指定 C 标准：

```bash
gcc -std=c11 -DUSE_DEFAULT_ARG default_arg.c -o default_arg
clang -DUSE_DEFAULT_ARG default_arg.c -o default_arg
```

## 预期结果

带默认值的版本编译失败，不会生成可执行文件。GCC 的报错大致如下，行号、列号和措辞随编译器版本、源码位置略有不同：

```
default_arg.c:21:22: error: expected ';', ',' or ')' before '=' token
   21 | int add(int a, int b = 10)
      |                      ^
```

报错位置就在 `=` 处。编译器读到 `int b` 之后，只期待 `,` 或 `)`，没有遇到 `=`，所以直接报语法错误。

## 为什么 C 语言不能给函数参数设默认值

1. **语法里没有这个特性**：C 标准规定的参数声明只有“类型 + 名字”，不包含 `= 值`，所以编译器在语法分析阶段就会报错。
2. **C 的设计追求简单直接**：C 的函数调用就是按顺序传参，实参个数必须与形参个数一致。默认参数需要编译器在调用处自动补全缺失的实参，C 没有提供这套机制。

## C 语言中的替代做法

**宏**（`USE_ALT_MACRO`）：用宏补上默认实参，已写进 `default_arg.c`。

```c
#define ADD1(a) add((a), 10)
```

调用 `ADD1(1)` 时，预处理器会把它展开成 `add((1), 10)`，所以结果是 `11`。
