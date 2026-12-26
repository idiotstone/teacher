# malloc 和 free 的使用

一句话：**`malloc` 只申请原始内存，`free` 只释放内存，它们是 C 的库函数，不会调用构造和析构。**

示例源码：[malloc_free_usage.c](malloc_free_usage.c)，和 [new_delete_usage.cpp](new_delete_usage.cpp) 一一对应。

```bash
gcc malloc_free_usage.c -o malloc_free_usage
./malloc_free_usage
```

预期输出：

```
--- 1. single variable ---
*a = 5
*b = 10
--- 2. array ---
sum = 30
calloc sum = 0
--- 3. struct ---
Point at (3, 4)
--- 4. struct array ---
ps[0] = (0, 0)
ps[1] = (0, 0)
--- 5. check the return value ---
allocation ok
```

需要头文件 `<stdlib.h>`。

## 1. 单个变量

```c
int *a = malloc(sizeof(int));   // 大小要自己写，内容未初始化
*a = 5;

free(a);
a = NULL;                       // 释放后置空
```

- `malloc` 返回 `void *`，C 里可以直接赋给 `int *`，不需要强转。
- 没有 `new int(10)` 这种带初始值的写法，要先 `malloc` 再手动赋值。

## 2. 数组

```c
int *arr = malloc(5 * sizeof(*arr));   // 总字节数 = 个数 × 元素大小
free(arr);                             // 数组也是同一个 free，没有 free[]
```

需要清零时用 `calloc`：

```c
int *zeros = calloc(4, sizeof(int));   // 申请 4 个 int，并且全部置 0
free(zeros);
```

`sizeof(*arr)` 比 `sizeof(int)` 好，改变量类型时不用同步修改。

## 3. 结构体：不会调用构造函数

```c
Point *p = malloc(sizeof(Point));
p->x = 3;     // 每个字段都要手动设置
p->y = 4;
free(p);      // 不会调用析构函数
```

C 没有构造和析构，字段初始化、内部资源释放都要自己写代码。

## 4. 结构体数组

```c
Point *ps = malloc(2 * sizeof(Point));
for (int i = 0; i < 2; i++) {
    ps[i].x = 0;
    ps[i].y = 0;       // 每个元素都要手动初始化
}
free(ps);
```

## 5. 失败处理

`malloc` 失败时返回 `NULL`，不会抛异常，所以必须判断：

```c
int *buf = malloc(4 * sizeof(int));
if (buf == NULL) {
    // 处理失败
}
free(buf);
```

`free(NULL)` 是安全的，什么都不做。

## 6. 和 new / delete 对照

| 方面 | `malloc` / `free` | `new` / `delete` |
| --- | --- | --- |
| 本质 | C 库函数 | C++ 运算符 |
| 头文件 | `<stdlib.h>` | 不需要 |
| 大小 | 手写 `sizeof` | 编译器按类型计算 |
| 返回类型 | `void *`，C 里不用强转，C++ 里要强转 | 带类型的指针 |
| 初始值 | 无，要手动赋值或用 `calloc` | `new int(10)`、`new Point(3, 4)` |
| 构造 / 析构 | 不调用 | 自动调用 |
| 数组释放 | 同一个 `free` | 必须用 `delete[]` |
| 失败时 | 返回 `NULL` | 默认抛出 `std::bad_alloc` |

## 7. 常见错误

| 错误 | 后果 | 正确做法 |
| --- | --- | --- |
| 忘记 `free` | 内存泄漏 | 每个 `malloc` 都有对应的 `free` |
| 不判断返回值 | 失败时解引用空指针，崩溃 | 使用前检查 `NULL` |
| 重复 `free` 同一个指针 | 未定义行为，常见崩溃 | 释放后立即置为 `NULL` |
| 释放后继续使用指针 | 悬空指针，未定义行为 | 释放后不再访问 |
| `malloc` 配 `delete`，`new` 配 `free` | 未定义行为 | 不要混用 |
| 使用 `malloc` 的内存前不初始化 | 读到随机值 | 手动赋值，或改用 `calloc` |

## 8. 小结

1. `malloc` 只给内存，`free` 只收内存，对象的初始化和清理都要自己做。
2. 每次 `malloc` / `calloc` 都要判断 `NULL`，每次 `free` 后建议置为 `NULL`。
3. C++ 里创建类对象用 `new` / `delete`，这样构造和析构才会被调用。
