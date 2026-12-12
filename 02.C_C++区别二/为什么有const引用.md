# 为什么有 const 引用

一句话：**const 引用同时做到三件事：不拷贝对象、函数不能修改它、还能接收临时值。** 普通引用和传值都做不到全部三条。

示例源码：[const_reference.cpp](const_reference.cpp)。

```bash
g++ const_reference.cpp -o const_reference
./const_reference
```

预期输出：

```
--- 1. pass by value ---
  (Doc copied)
  pages = 100
--- 2. pass by reference ---
  pages = 100
  after clear(): pages = 0
--- 3. pass by const reference ---
  pages = 100
--- 4. const reference accepts a temporary ---
  pages = 5
```

## 1. 传值：会拷贝

```cpp
void print_value(Doc d);
```

调用时把整个对象复制给 `d`。示例里 `Doc` 的拷贝构造函数会打印一行，所以能看到 `(Doc copied)`。对象很大时，拷贝又慢又占内存。

## 2. 传引用：不拷贝，但函数能改原对象

```cpp
void print_ref(Doc &d);
void clear(Doc &d);    // d.pages = 0
```

`d` 是原对象的别名，没有拷贝，输出里也没有 `(Doc copied)`。但函数里可以随便修改，示例里 `clear(doc2)` 之后 `pages` 变成了 0。

如果一个函数本来只想读，却能改调用方的对象，既不安全，调用方也没法从函数签名看出它会不会改。

## 3. const 引用：不拷贝，也不能改

```cpp
void print_const_ref(const Doc &d);
```

- 没有拷贝，输出里没有 `(Doc copied)`。
- `const` 表示通过 `d` 只能读，不能写。函数里写 `d.pages = 0;` 会编译报错。
- 看函数签名就知道它不会改你的对象。

三种方式对比：

| | 拷贝 | 函数能改原对象 | 能接收临时值 |
| --- | --- | --- | --- |
| 传值 `Doc d` | 会 | 不能，改的是副本 | 能 |
| 传引用 `Doc &d` | 不会 | 能 | 不能 |
| 传 const 引用 `const Doc &d` | 不会 | 不能 | 能 |

## 4. 为什么 const 引用能接收临时值

先看有名字的变量和没有名字的临时对象，传给普通引用有什么不同：

```cpp
Doc doc2(100);
print_ref(doc2);            // 可以：doc2 是有名字的变量，一直存在到 main 结束
print_ref(Doc(5));          // 编译报错：Doc(5) 是临时对象，没有名字，这条语句结束就销毁
print_const_ref(Doc(5));    // 可以：const 引用只读，允许绑定临时对象
```

| | `print_ref(doc2)` | `print_ref(Doc(5))` |
| --- | --- | --- |
| 实参 | 有名字的变量 | 没有名字的临时对象 |
| 存活时间 | 到 `main` 结束 | 到这条语句结束 |
| 绑定到 `Doc &` | 可以 | 不可以，编译报错 |
| 绑定到 `const Doc &` | 可以 | 可以 |

普通引用 `Doc &` 不允许绑定临时对象，原因有两个：

- 调用方拿不到这个对象，函数改了它，调用方也看不到结果。
- 它马上就销毁，改了也白改，这种写法往往是写错了，所以编译时直接拦下。

const 引用只读不改，就允许绑定临时对象。

如果想让普通引用的函数也能处理临时值，有两种办法：

```cpp
Doc tmp(5);
print_ref(tmp);                // 先给它起个名字，再传

void print_ref(const Doc &d);  // 或者把参数改成 const 引用
```

这样同一个函数既能传变量，也能传临时值和字面量，用起来更方便。

## 5. 错误示例

示例源码里用宏开关演示两种错误，默认关闭，打开对应的宏就会编译报错：

```bash
g++ -DERR_MODIFY const_reference.cpp -o const_reference   # 通过 const 引用修改对象
g++ -DERR_TEMP const_reference.cpp -o const_reference     # 普通引用绑定临时对象
```

| 宏 | 错误写法 | 结果 |
| --- | --- | --- |
| `ERR_MODIFY` | `void f(const Doc &d) { d.pages = 0; }` | 编译报错：不能修改只读对象的成员 |
| `ERR_TEMP` | `print_ref(Doc(5));` | 编译报错：非 const 引用不能绑定临时对象 |

## 6. 小结

1. 传值会拷贝，对象大时代价高。
2. 传普通引用不拷贝，但函数能修改原对象，也不能接收临时值。
3. const 引用不拷贝、不能修改、能接收临时值，所以函数只读参数时，一般写 `const T &`。
