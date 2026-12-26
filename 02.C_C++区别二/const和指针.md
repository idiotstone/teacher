# const 和指针

一句话：**看 `const` 在 `*` 的左边还是右边。在左边，锁住的是指针指向的对象；在右边，锁住的是指针本身。**

示例源码：[const_pointer.cpp](const_pointer.cpp)。

```bash
g++ const_pointer.cpp -o const_pointer
./const_pointer
```

预期输出：

```
--- 1. int *p1: object and pointing can both change ---
  after *p1 = 10: a = 10
  after p1 = &b: *p1 = 2
--- 2. const int *p2: object is read-only through p2, pointing can change ---
  *p2 = 10
  after p2 = &b: *p2 = 2
  after a = 20 directly: *p2 = 20
--- 3. int * const p3: pointing is fixed, object can change ---
  after *p3 = 30: a = 30
--- 4. const int * const p4: both are fixed ---
  *p4 = 30
--- 5. assignment between pointer types ---
  const int *ro = &a: *ro = 30
  const int *ro2 = &cx: *ro2 = 5
```

## 1. 四种写法

```cpp
int a = 1;
int b = 2;

int *p1 = &a;                 // 普通指针
const int *p2 = &a;           // 指向常量的指针（const 在 * 左边）
int * const p3 = &a;          // 常量指针（const 在 * 右边）
const int * const p4 = &a;    // 两边都有 const
```

| 变量 | 读法 | 能改指向（`p = &b`） | 能改对象（`*p = 5`） |
| --- | --- | --- | --- |
| `p1` | 指向 int 的指针 | 能 | 能 |
| `p2` | 指向 const int 的指针 | 能 | 不能 |
| `p3` | 指向 int 的 const 指针 | 不能 | 能 |
| `p4` | 指向 const int 的 const 指针 | 不能 | 不能 |

## 2. 怎么读：以 `*` 为界，从右往左

- `const int *p2`：`p2` 是一个指针（`*`），指向 `const int`。`const` 修饰的是 `int`，所以对象不能改。
- `int * const p3`：`p3` 是一个 `const`，是指针（`*`），指向 `int`。`const` 修饰的是 `p3` 自己，所以指向不能改。

`const int *p` 和 `int const *p` 是同一个意思，因为 `const` 都在 `*` 的左边。

## 3. 分别如何生效

### 3.1 `const int *p`：不能通过 p 改对象

```cpp
const int *p2 = &a;

p2 = &b;      // 正确：指针本身可以改指向
*p2 = 5;      // 错误：不能通过 p2 修改对象
```

注意：限制的只是“通过 `p2` 修改”。`a` 本身不是 const，直接写 `a = 5;` 仍然合法。

### 3.2 `int * const p`：不能改指向

```cpp
int * const p3 = &a;

*p3 = 5;      // 正确：可以通过 p3 修改 a
p3 = &b;      // 错误：p3 自己是 const，不能再指向别处
```

因为之后不能再赋值，所以 `p3` 必须在定义时初始化。它和引用很像：绑定后不能改绑，但能修改对象。

### 3.3 `const int * const p`：两个都不能改

```cpp
const int * const p4 = &a;

*p4 = 5;      // 错误
p4 = &b;      // 错误
```

## 4. 赋值时的规则

```cpp
int x = 1;
const int cx = 2;

const int *p = &x;    // 正确：非 const 对象可以交给“只读指针”
int *q = &cx;         // 错误：const 对象不能交给“可写指针”
```

规则：**可以加限制，不能去掉限制。** 把 `int *` 赋给 `const int *` 是加上限制，允许；反过来是丢掉限制，编译器会报错。

## 5. 常见用法：函数参数

```cpp
void print(const int *p);   // 承诺只读，不会通过 p 修改对象
void fill(int *p);          // 会通过 p 修改对象
```

参数是 `const int *` 时，调用方可以放心传入自己的数据，函数里也不能误改。

## 6. 小结

1. `const` 在 `*` 左边（`const int *p`）：对象只读，指向可改。
2. `const` 在 `*` 右边（`int * const p`）：指向不可改，对象可改。
3. 两边都有：指向和对象都不可改。
4. 读法：以 `*` 为界，`const` 靠近谁就修饰谁。
5. 可以把 `int *` 赋给 `const int *`，不能反过来。

## 7. 编译报错演示

示例里的错误写法默认都关着，用 `-D` 打开一个，就能看到编译器报错（每次只开一个）：

| 宏 | 触发的错误写法 | 违反的规则 |
| --- | --- | --- |
| `ERR_P2_WRITE` | `*p2 = 5;` | `const int *` 不能通过指针改对象 |
| `ERR_P3_REBIND` | `p3 = &b;` | `int * const` 不能改指向 |
| `ERR_P4_WRITE` | `*p4 = 5;` | `const int * const` 不能改对象 |
| `ERR_P4_REBIND` | `p4 = &b;` | `const int * const` 不能改指向 |
| `ERR_CONST_TO_NONCONST` | `int *rw = &cx;` | 不能把 `const int *` 赋给 `int *` |

```bash
g++ -DERR_P2_WRITE const_pointer.cpp -o const_pointer
g++ -DERR_P3_REBIND const_pointer.cpp -o const_pointer
g++ -DERR_P4_WRITE const_pointer.cpp -o const_pointer
g++ -DERR_P4_REBIND const_pointer.cpp -o const_pointer
g++ -DERR_CONST_TO_NONCONST const_pointer.cpp -o const_pointer
```

也可以把源码顶部对应的 `// #define ...` 行取消注释，效果相同。
