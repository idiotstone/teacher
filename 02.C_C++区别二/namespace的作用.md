# namespace 的作用

一句话：**namespace（命名空间）给名字加一层“姓氏”，让不同地方可以使用同名的函数、变量、类而不冲突。**

## 1. 要解决的问题：名字冲突

C 语言没有命名空间，所有全局函数和全局变量共用一张名字表，同名就冲突。

比如两个人各自写了一个库，都有 `print` 函数，放进同一个项目，链接时就会报 `multiple definition of 'print'`。

C 里常见的绕法是给名字加前缀，例如 `liba_print`、`libb_print`。这样能避免冲突，但名字又长又难看，全靠大家自觉。

C++ 用 `namespace` 把这件事交给语言本身处理。

## 2. 基本用法

```cpp
namespace A {
void print() { std::cout << "A::print" << std::endl; }
}

namespace B {
void print() { std::cout << "B::print" << std::endl; }
}

int main()
{
    A::print();   // 调用 A 里的 print
    B::print();   // 调用 B 里的 print
}
```

- `A::print` 和 `B::print` 是两个不同的函数，名字里带着各自的命名空间。
- `::` 叫作用域运算符，意思是“到某某空间里去找”。

示例源码：[namespace_demo.cpp](namespace_demo.cpp)。

```bash
g++ namespace_demo.cpp -o namespace_demo
./namespace_demo
```

预期输出：

```
A::print
B::print
```

## 3. 三种使用方式

```cpp
// 1. 每次写全名，最清楚，不会出错
A::print();

// 2. using 声明：只把指定的一个名字引进来
using A::print;
print();

// 3. using 指令：把整个命名空间的名字都引进来
using namespace A;
print();
```

注意：第 3 种在大范围使用时，会把冲突问题带回来。如果同时 `using namespace A;` 和 `using namespace B;`，再直接写 `print()`，编译器会报“不明确”（ambiguous）。

建议：

- 头文件里不要写 `using namespace xxx;`，否则所有包含它的文件都被连带影响。
- `.cpp` 文件里可以按需使用，范围越小越好，例如写在函数内部。

## 4. using 声明和 using 指令的区别

| 方面 | using 声明 `using A::x;` | using 指令 `using namespace A;` |
| --- | --- | --- |
| 引入的范围 | 只引入指定的一个名字 | 引入整个命名空间的所有名字 |
| 同名冲突 | 写下声明时就报错 | 写下指令不报错，用到有冲突的名字时才报“不明确” |

简单理解：using 声明相当于在当前位置真的声明了这个名字，using 指令只是让编译器查找名字时多去几个命名空间里找。

示例源码：[using_diff.cpp](using_diff.cpp)。`A` 和 `B` 里都有一个变量 `x`。

```bash
g++ using_diff.cpp -o using_diff
g++ -DUSE_AMBIGUOUS_USE using_diff.cpp -o using_diff
g++ -DUSE_DECLARATION using_diff.cpp -o using_diff
```

- 第一条用 using 指令，同时写了 `using namespace A;` 和 `using namespace B;`，预期编译成功，输出 `1 2`。指令本身不报错，用带前缀的 `A::x`、`B::x` 也没问题。
- 第二条在上面基础上直接写 `x`，预期编译失败，报错大致是 `reference to 'x' is ambiguous`。用到时才暴露冲突。
- 第三条改用 using 声明，写 `using A::x;` 和 `using B::x;`，预期编译失败，报错大致是 `x conflicts with a previous declaration`。写第二条声明时就冲突，哪怕后面没用到 `x`。

## 5. 你天天在用的例子：std

`std::cout`、`std::string`、`std::vector` 里的 `std` 就是标准库的命名空间。标准库的名字都放在 `std` 里，所以你自己定义一个叫 `string` 或 `vector` 的东西，不会和标准库冲突。

## 6. 小结

| 方面 | C | C++ |
| --- | --- | --- |
| 有没有命名空间 | 没有 | 有 |
| 避免重名的办法 | 手动加前缀，如 `liba_print` | `namespace A { ... }`，用 `A::print` 访问 |
| 同名全局函数放在一起 | 链接报错 | 放在不同命名空间就不冲突 |

作用总结：

1. **避免命名冲突**：不同模块、不同库可以放心使用同样的名字。
2. **组织代码**：相关的函数和类放进同一个命名空间，从名字就能看出归属。
