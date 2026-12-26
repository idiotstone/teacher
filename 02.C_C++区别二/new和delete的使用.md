# new 和 delete 的使用

一句话：**`new` 申请内存并构造对象，`delete` 析构对象并释放内存，必须成对使用。**

示例源码：[new_delete_usage.cpp](new_delete_usage.cpp)。

```bash
g++ new_delete_usage.cpp -o new_delete_usage
./new_delete_usage
```

预期输出：

```
--- 1. single variable ---
*a = 5
*b = 10
--- 2. array ---
sum = 30
--- 3. object with constructor arguments ---
Point(3, 4)
Point at (3, 4)
~Point(3, 4)
--- 4. object array ---
Point() (0, 0)
Point() (0, 0)
~Point(0, 0)
~Point(0, 0)
--- 5. nothrow ---
allocation ok
```

## 1. 单个变量

```cpp
int *a = new int;       // 未初始化，使用前要先赋值
*a = 5;
int *b = new int(10);   // 初始化为 10

delete a;
delete b;
a = nullptr;            // 释放后置空，避免悬空指针
b = nullptr;
```

- `new int` 返回 `int *`，不需要强转，也不需要写 `sizeof`。
- 用 `delete` 释放，不是 `delete[]`。

## 2. 数组

```cpp
int *arr = new int[5];
arr[0] = 1;

delete[] arr;           // 数组必须用 delete[]
arr = nullptr;
```

- `new T[n]` 对应 `delete[]`。
- `new[]` 配 `delete`、或者 `new` 配 `delete[]`，都是未定义行为。

## 3. 对象：new 会调用构造函数

```cpp
Point *p = new Point(3, 4);   // 括号里的参数交给构造函数
p->print();
delete p;                     // 先调用析构函数，再释放内存
```

输出里 `Point(3, 4)` 在前，`~Point(3, 4)` 在后，对应构造和析构。这是 `malloc` / `free` 做不到的。

## 4. 对象数组

```cpp
Point *ps = new Point[2];     // 每个元素都调用一次默认构造函数
delete[] ps;                  // 每个元素都调用一次析构函数
```

- 用 `new Point[2]` 要求 `Point` 有默认构造函数。
- 如果错写成 `delete ps;`，只会析构第一个元素，是未定义行为。

## 5. 分配失败怎么处理

默认的 `new` 失败时抛出 `std::bad_alloc`，不会返回空指针：

```cpp
try {
    int *p = new int[100000000000];
    delete[] p;
} catch (const std::bad_alloc &e) {
    // 处理失败
}
```

不想用异常，可以用 `nothrow` 版本，失败时返回 `nullptr`，需要包含 `<new>`：

```cpp
int *buf = new (std::nothrow) int[4];
if (buf == nullptr) {
    // 处理失败
}
delete[] buf;
```

注意：用默认的 `new` 之后再写 `if (p == nullptr)` 没有意义，因为失败时根本不会返回。

## 6. 常见错误

| 错误 | 后果 | 正确做法 |
| --- | --- | --- |
| 忘记 `delete` | 内存泄漏 | 每个 `new` 都有对应的 `delete` |
| `new[]` 配 `delete` | 未定义行为 | `new[]` 配 `delete[]` |
| 重复 `delete` 同一个指针 | 未定义行为，常见崩溃 | 释放后立即置为 `nullptr`，对空指针 `delete` 是安全的 |
| 释放后继续使用指针 | 悬空指针，未定义行为 | 释放后不再访问，置为 `nullptr` |
| `new` 配 `free`、`malloc` 配 `delete` | 未定义行为，构造 / 析构也对不上 | 不要混用 |

## 7. 小结

| 用途 | 申请 | 释放 |
| --- | --- | --- |
| 单个变量 / 对象 | `new T` 或 `new T(args)` | `delete p` |
| 数组 | `new T[n]` | `delete[] p` |
| 失败返回空指针 | `new (std::nothrow) T` | `delete p` |

1. `new` 和 `delete` 必须成对，数组形式也必须成对。
2. 对象用 `new` / `delete`，构造函数和析构函数才会被调用。
3. 释放后把指针置为 `nullptr`。
4. 实际项目里更推荐用智能指针（`std::unique_ptr`）或容器（`std::vector`），让对象自动释放。
