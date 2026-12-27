
# 自定义 String 的其它运算符

一句话：**除了构造、析构、拷贝构造和赋值，`String` 还重载了 `[]`、`==`/`!=`、`find`、`substr`、`+` 和流运算符，让它用起来和 `std::string` 一样自然**——但其中 `find`、`substr` 这两个本该加 `const` 的函数，这份演示代码里其实还没有补上，是一个留给你发现的缺口。

示例源码：[lesson13_mystring.cpp](lesson13_mystring.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "10.运算符重载2/lesson13_mystring.cpp" -o lesson13_mystring.exe
printf 'CppRocks\n' | ./lesson13_mystring.exe
```

预期输出（与 `std::string` 版本几乎一致，仅 `find "abc"` 这一行不同）：
```
find "World" in s9: 6
find "abc" in s9: -1
```

> 自定义的 `String::npos` 直接取 `-1`（有符号 `int`），这里会打印出看得懂的 `-1`；标准库的 `std::string::npos` 是无符号类型的最大值，打印出来是一长串数字（参见[《std::string 常用方法》](std_string常用方法.md)）。两者的类型不一样，不要混用“`npos` 就该是 `-1`”这个假设去套标准库。

## 1. operator[]：返回引用，可读可写

```cpp
char& operator[](int index) {
    assert(index >= 0 && index < length());
    return mpStr[index];
}
```

返回 `char&` 而不是 `char`，调用者才能像 `s1[0] = 'h';` 这样直接修改字符串内容。`assert` 在这里做越界检查——但要注意：**`assert` 在定义了 `NDEBUG` 的发布构建中会被整体去掉**，不能把它当成生产环境里唯一的越界防线，那只是调试阶段的辅助手段。

### 1.1 assert 的工作原理和为什么它不是"生产防线"

`assert(表达式)` 本质上是一个宏：如果表达式求值为假，它会打印一条包含文件名、行号、表达式内容的诊断信息，然后调用 `abort()` 直接终止程序；如果为真，什么都不做。它的设计初衷是帮助开发者在**开发和调试阶段**尽早发现"本不应该发生"的逻辑错误（比如这里的数组越界），而不是用来处理"用户输入可能出错"这类正常业务里会发生的情况。关键的一点是：只要编译时定义了宏 `NDEBUG`（很多项目的发布/Release 构建会自动定义这个宏），所有 `assert(...)` 语句会被预处理器整体替换成空语句，里面的表达式连求值都不会发生——这意味着如果某段代码依赖 `assert` 里的表达式产生某个必要的副作用（这是一种常见的错误用法），发布构建下这段逻辑会被整体跳过。正确的理解是：`assert` 检查的是"按照程序逻辑绝不应该发生的内部错误"（调用者违反了约定，比如传了一个越界下标），而不是"可能发生的外部输入错误"（比如用户输入了格式错误的数据），后者应该用返回错误码、抛异常等机制在发布构建里也能正常工作的方式来处理。

## 2. find、substr：还留着没补上的 const

```cpp
int find(const char* str) { ... }                       // 没有 const
String substr(int beginIdx) { ... }                      // 没有 const
String substr(int beginIdx, int endIdx) { ... }           // 没有 const
```

这两个函数只读取字符串内容，不修改对象，本该和 `operator==`/`operator!=`（已经补了 `const`）一样加上尾部 `const`。但在这份演示代码里，它们其实**还没有补上**——这意味着，如果有一个 `const String` 对象，调用它的 `find` 或 `substr` 会编译失败（“丢弃了 const 限定符”）。这是留给你练习时去发现和修复的缺口，不要以为代码注释说“已修正”就不用再检查。

这正好呼应《06.类和对象四》里讲过的 const 成员函数规则：`const` 对象只能调用 `const` 方法。`find`/`substr` 缺了 `const`，表面上看普通对象照样能用、程序照样能跑，这类"缺陷不影响当前测试用例"的问题恰恰是代码审查里最容易被忽略、却会在后续真正遇到 `const String` 参数时突然暴露出来的隐患——补 `const` 不是锦上添花的细节，而是让类的接口诚实反映"这个方法到底会不会修改对象"。

## 3. operator+：全局友元，制造一个新对象

```cpp
String operator+(const String& lhs, const String& rhs) {
    int newLen = lhs.length() + rhs.length();
    char* buffer = new char[newLen + 1];
    std::strcpy(buffer, lhs.mpStr);
    std::strcat(buffer, rhs.mpStr);
    String result(buffer);
    delete[] buffer;     // 中转缓冲用完就还
    return result;       // 可能被 NRVO 直接构造在调用方的位置
}
```

写成全局友元函数（不是成员），是为了让左右两个操作数地位对称——这和[09 课时讲过的“成员 vs 全局写法”](../09.运算符重载1/运算符重载的两种写法(成员vs全局).md)是同一个道理。`return result;` 这里是否会发生额外拷贝，取决于[05 课时讲过的 NRVO](../05.类和对象三/返回值优化NRVO.md)是否生效。

### 3.1 operator+= 的缺失：和 std::string 的一个差距

对照《std::string 常用方法》里提到的 `+=`/`append`，这份 `String` 类目前只提供了 `operator+`，没有提供 `operator+=`——这意味着每次拼接都要走"分配一块新的中转缓冲、拼接、再构造一个新 `String`"的完整流程，即使只是在原字符串末尾追加一小段内容，也无法像 `std::string::operator+=` 那样原地扩展。给 `String` 补上 `operator+=`，并让 `operator+` 复用它（参照《09.复合赋值与比较运算符》里"用 `+=` 实现 `+`"的套路），是一个很好的巩固练习，也是让这个自定义类更接近标准库体验的下一步。

## 4. 练习

1. 给 `find`、`substr` 补上缺失的 `const`，构造一个 `const String` 对象，验证补上之前编译失败、补上之后能正常调用。
2. 给 `String` 实现 `operator+=`，让它在容量足够时原地扩展、不够时才重新分配，并改写 `operator+` 让它基于 `operator+=` 实现。
3. 解释：为什么 `assert` 里的检查即使去掉（`NDEBUG` 构建），`operator[]` 本身的行为依然是"访问越界下标"而不是"程序一定崩溃"——这和《08.类模板》里讲到的 `vector` 越界是未定义行为是同一类问题。

## 5. 小结

1. `operator[]` 返回引用以支持修改；里面的 `assert` 只是调试辅助，发布构建里可能被整体去掉，不能当唯一防线，它检查的是"程序逻辑错误"而不是"外部输入错误"。
2. `find`、`substr` 本该加 `const`，这份演示代码里其实还没补上——是留给练习发现的缺口，不要只看注释说“已修正”；缺少 `const` 的影响只有在遇到 `const` 对象时才会暴露。
3. `operator+` 写成全局友元，是为了让左右操作数地位对称；它目前没有配套的 `operator+=`，是和标准库 `std::string` 相比还可以继续完善的地方。
4. 自定义 `npos = -1` 只是教学简化，和标准库无符号的 `npos` 类型不同，不能混用假设。
"}}