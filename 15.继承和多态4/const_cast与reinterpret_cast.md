
# const_cast 与 reinterpret_cast

一句话：**`const_cast` 用来去掉（或加上）`const`/`volatile` 这类 cv 限定，但去掉 `const` 之后能不能安全地修改，取决于这个对象本来是不是真的 `const`；`reinterpret_cast` 是最底层、最危险的转换，按位重新解释一块内存，几乎不保证任何安全性，工程里应该尽量避免使用。**

示例源码：[lesson18_casts.cpp](lesson18_casts.cpp)（第 3、4 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "15.继承和多态4/lesson18_casts.cpp" -o lesson18_casts.exe
./lesson18_casts.exe
```

预期输出（节选）：
```
-- 3. const_cast --
after const_cast write, normal = 40
-- 4. reinterpret_cast --
first byte of 65 as int = 65
```

## 1. const_cast：去掉 const 安全与否，看对象本身

```cpp
int normal = 30;
const int* cp = &normal;              // cp 这个指针的类型加了 const
int* wp = const_cast<int*>(cp);       // 去掉指针类型上的 const
*wp = 40;                              // 安全：normal 本身不是 const 对象
```

这里安全的关键是：`normal` 这个变量**本身**就是一个普通的（非 `const`）`int`，只是 `cp` 这个指针被声明成了 `const int*`——`const_cast` 去掉的只是指针类型上的 `const` 限定，而不是“把一个真正的常量变得可以修改”。

```cpp
// const int fixed = 10;
// int* bad = const_cast<int*>(&fixed);
// *bad = 20;     // 未定义行为：fixed 本身就是 const 对象，不能被修改
```

如果一个对象本来就声明成 `const`（像这里的 `fixed`），用 `const_cast` 去掉指针上的 `const` 限定之后再去修改它，是未定义行为——`const_cast` 只是“骗过”了类型系统的检查，并不能真的让一个本质上不可变的对象变得可以安全修改。

## 2. const_cast 一个合理的真实用途：避免 const/非 const 重载的重复代码

本课前面《06.const成员函数与mutable》提到过，同一个方法名可以提供 const 和非 const 两个重载版本（比如 `operator[]`）。如果这两个版本的核心逻辑完全一样、只是返回值的 const 性不同，分别手写两份几乎相同的代码是一种重复。一个经过验证的安全技巧是：**让非 const 版本调用 const 版本，再用 `const_cast` 把结果的 const 去掉**：

```cpp
class Buffer {
public:
    const char& at(int i) const {      // 真正的实现只写一份，放在 const 版本里
        return data[i];
    }
    char& at(int i) {                   // 非 const 版本：转调 const 版本，再去掉结果的 const
        return const_cast<char&>(static_cast<const Buffer&>(*this).at(i));
    }
private:
    char data[64];
};
```

这里的安全性来自一个关键前提：`at(int)` 这个非 const 版本本身是通过一个**非 const** 的 `Buffer` 对象调用的——也就是说，虽然内部临时把 `*this` 转换成 `const Buffer&` 去调用 const 版本，但 `*this` 指向的对象本身从来就不是 const 的，所以最后 `const_cast<char&>` 去掉 const 再返回，不违反"不能修改真正的 const 对象"这条底线。这个写法在熟悉 `const_cast` 风险的前提下是被广泛接受的工程技巧，可以把 `at()` 的核心逻辑维护成一份，避免两份几乎相同代码未来可能"改一处忘一处"的风险——反过来，不建议写成"非 const 版本放真正逻辑，const 版本去调非 const 版本再加 const"，因为后一种写法等于从 const 版本里绕出去调用了一个本不该在只读场景里出现的非 const 操作，方向反了。

## 3. reinterpret_cast：按位重新解释，最危险

```cpp
int num = 65;
char* byte0 = reinterpret_cast<char*>(&num);   // 把 int* 强行当成 char* 使用
std::cout << static_cast<int>(*byte0) << '\n';  // 取出 num 的第一个字节
```

`reinterpret_cast` 不做任何类型相关的转换规则检查，只是告诉编译器“把这块内存的地址按另一种类型来解释”。这个例子里查看整数的第一个字节，依赖机器的字节序（小端机器上 `65` 的第一个字节就是 `65` 本身），换一台字节序不同的机器结果就不一样——这正说明了 `reinterpret_cast` 强依赖具体平台的底层表示，几乎不具备可移植性。

更危险的用法（比如把数据指针强转成函数指针）依赖对齐、调用约定等更底层的假设，工程中应该尽量避免使用 `reinterpret_cast`，只在确实需要处理底层二进制表示（比如序列化、硬件交互）时谨慎使用。

## 4. 四种强转的分工（对照表）

| 转换 | 主要用途 | 安全边界 |
| --- | --- | --- |
| `static_cast` | 数值转换、明确的继承转换 | 下行转换不检查实际类型 |
| `dynamic_cast` | 多态体系里安全的向下/横向转换 | 需要多态类型；失败返回 nullptr 或抛异常 |
| `const_cast` | 调整 cv 限定 | 去 const 不等于能安全修改，要看对象本身是否真的 const |
| `reinterpret_cast` | 底层二进制表示相关的转换 | 强依赖平台和类型细节，通常应避免 |

记住这个选择顺序：遇到需要强制类型转换的场景，优先考虑 `static_cast`（最常用、检查最多），其次按需考虑 `dynamic_cast`（继承体系里的安全转换）或 `const_cast`（只调整 cv 限定），`reinterpret_cast` 放在最后——只有确实别无选择、要直接操作底层字节时才使用它。

## 5. 练习

1. 用第 2 节的套路，给《10.自定义String类的所有权与资源管理》里的 `String` 类的 `operator[]` 补充一个 const 版本，让非 const 版本转调 const 版本并用 `const_cast` 去掉结果的 const，验证这样改动之后两个版本行为是否一致、代码是否避免了重复。
2. 解释：为什么"`reinterpret_cast` 把 int 的第一个字节解释出来"这个例子的结果依赖机器的字节序？如果换成大端机器，这个程序的输出会有什么不同？

## 6. 小结

1. `const_cast` 去掉 `const` 限定后能否安全修改，关键看这个对象本身原来是不是真的声明为 `const`。
2. 修改一个本来就是 `const` 的对象是未定义行为，`const_cast` 不能让这件事变安全；但"非 const 重载转调 const 重载、再用 const_cast 去掉结果的 const"是一个被广泛接受的、用来避免重复代码的合理用法。
3. `reinterpret_cast` 按位重新解释内存，几乎不提供类型安全保证，强依赖平台细节，工程中应尽量避免。
4. 四种强制类型转换分工不同：数值/继承转换用 `static_cast`，安全多态转换用 `dynamic_cast`，调整 const 用 `const_cast`，底层二进制操作才考虑 `reinterpret_cast`，选择时应该按这个优先顺序从上往下考虑。
