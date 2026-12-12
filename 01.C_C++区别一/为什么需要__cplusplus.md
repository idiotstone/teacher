# 为什么需要 __cplusplus

结论：`extern "C"` 只有 C++ 认识，C 编译器看到会报语法错误。而同一份头文件常常既要给 C 用，也要给 C++ 用，所以需要一个办法让只有 C++ 编译器才看到 `extern "C"`。`__cplusplus` 就是做这个判断的宏。

## __cplusplus 是什么

`__cplusplus` 是 C++ 编译器预定义的宏，C 编译器不会定义它。

| 编译器 | 是否定义 `__cplusplus` |
| --- | --- |
| C 编译器（gcc 编译 `.c`） | 否 |
| C++ 编译器（g++ 编译 `.cpp`） | 是 |

它的值是一个数字，表示 C++ 标准的版本：

| 标准 | 值 |
| --- | --- |
| C++98 | `199711L` |
| C++11 | `201103L` |
| C++14 | `201402L` |
| C++17 | `201703L` |
| C++20 | `202002L` |

## 为什么头文件里要用它

`extern "C"` 不是 C 的语法。如果头文件里直接写：

```c
extern "C" {
int add(int a, int b);
}
```

C++ 编译器能正常处理，C 编译器会报语法错误。

加上 `__cplusplus` 判断后，两边都能用（见 `mylib.h`）：

```c
#ifdef __cplusplus
extern "C" {
#endif

int add(int a, int b);

#ifdef __cplusplus
}
#endif
```

- **C 编译器**：没有定义 `__cplusplus`，`#ifdef` 里的内容被预处理器丢掉，只剩 `int add(int a, int b);`。
- **C++ 编译器**：定义了 `__cplusplus`，保留 `extern "C" { ... }`，`add` 按 C 的符号名处理。

这样同一份头文件，C 库的作者写一次，C 和 C++ 的使用者都能直接 `#include`。

## 动手验证

看两个编译器各自是否定义了 `__cplusplus`：

```bash
echo | gcc -dM -E -x c - | grep __cplusplus
echo | g++ -dM -E -x c++ - | grep __cplusplus
```

- 第一条预期没有输出。
- 第二条预期输出 `#define __cplusplus 后面跟一个数字`，数字取决于默认的 C++ 标准。

看同一份头文件被两个编译器预处理后的样子：

```bash
gcc -E -x c mylib.h
g++ -E -x c++ mylib.h
```

- 第一条预期输出里没有 `extern "C"`。
- 第二条预期输出里有 `extern "C" {`。

再看去掉保护之后 C 编译器的反应。把 `mylib.h` 里的 `#ifdef __cplusplus` 和对应的 `#endif` 去掉，只留下 `extern "C" {` 和 `}`，再编译：

```bash
gcc -c mylib.c -o mylib.o
```

预期编译失败，报语法错误，因为 C 不认识 `extern "C"`。验证完记得把保护恢复。

## 注意

- 用 `#ifdef __cplusplus` 判断即可，不要依赖它的具体数值，除非要区分 C++ 标准版本。
- MSVC 默认不更新 `__cplusplus` 的值，一直是 `199711L`，加上编译选项 `/Zc:__cplusplus` 才会给出真实版本。只用 `#ifdef` 判断是否为 C++ 时，这一点不影响。
