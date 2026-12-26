# const 和二级指针

一句话：**二级指针 `int **pp` 有三层，`const` 可以写在三个位置，写在哪里就锁住哪一层。**

前置内容：一级指针和 `const` 的结合，见 [const和指针.md](const和指针.md)。

示例源码：[const_double_pointer.cpp](const_double_pointer.cpp)。

```bash
g++ const_double_pointer.cpp -o const_double_pointer
./const_double_pointer
```

预期输出：

```
--- 1. int **pp: nothing is locked ---
  after **pp = 10: a = 10
  after *pp = pb: *pa = 2
  after pp = &pb: **pp = 2
--- 2. const int **p1: **p1 is read-only ---
  **p1 = 10
  after *p1 = &b: **p1 = 2
  after p1 = &cpb: **p1 = 10
--- 3. int * const *p2: *p2 is locked ---
  after **p2 = 20: a = 20
  after p2 = &pb: **p2 = 2
--- 4. int ** const p3: p3 itself is locked ---
  after **p3 = 30: a = 30
  after *p3 = pb: *pa = 2
--- 5. const int * const * const p4: all three locked ---
  **p4 = 30
--- 6. adding const to int ** ---
  const int * const *safe = pp: **safe = 30
--- 7. const char * const *: read-only array of strings ---
  names[0] = alice
  names[1] = bob
```

## 1. 先分清三层

```cpp
int a = 1;
int *pa = &a;
int **pp = &pa;
```

| 表达式 | 是什么 | 类型 |
| --- | --- | --- |
| `pp` | 二级指针本身 | `int **` |
| `*pp` | `pp` 指向的一级指针，也就是 `pa` | `int *` |
| `**pp` | 最终的对象，也就是 `a` | `int` |

每一层都可以被修改：改 `pp` 是让它指向别的一级指针，改 `*pp` 是让 `pa` 指向别的对象，改 `**pp` 是修改 `a` 的值。`const` 有三个位置，对应锁住这三层。

## 2. const 的三个位置

```cpp
const int **p1;       // 锁住 **p1：最终的 int
int * const *p2;      // 锁住 *p2：中间的一级指针
int ** const p3;      // 锁住 p3：二级指针自己
```

读法同一级指针：**`const` 修饰紧挨在它左边的部分**；写在最左边时，修饰右边的 `int`。

| 写法 | 读法 | 锁住 |
| --- | --- | --- |
| `const int **p1` | p1 是指针，指向指针，指向 const int | `**p1` |
| `int * const *p2` | p2 是指针，指向 const 指针，指向 int | `*p2` |
| `int ** const p3` | p3 是 const 指针，指向指针，指向 int | `p3` |

## 3. 分别如何生效

### 3.1 `const int **p1`：最终的对象不能改

```cpp
const int *cpa = &a;
const int **p1 = &cpa;

*p1 = &b;     // 正确：cpa 可以改成指向别处
p1 = &cpb;    // 正确：p1 自己可以改指向
**p1 = 5;     // 错误：不能通过 p1 修改最终的 int
```

### 3.2 `int * const *p2`：中间的一级指针不能改

```cpp
int * const *p2 = &pa;

**p2 = 20;    // 正确：最终的 int 可以改
p2 = &pb;     // 正确：p2 自己可以改指向
*p2 = pa;     // 错误：*p2 是 const 指针，不能再赋值
```

### 3.3 `int ** const p3`：二级指针自己不能改

```cpp
int ** const p3 = &pa;    // 必须在定义时初始化

**p3 = 30;    // 正确
*p3 = pb;     // 正确：pa 可以改成指向别处
p3 = &pb;     // 错误：p3 自己是 const，不能改指向
```

### 3.4 三处都加 const

```cpp
const int * const * const p4 = &cpa;
```

三层都不能改，只能读 `**p4`。

## 4. 八种组合

三个位置各有“加”或“不加”，一共 8 种。表中“能”表示这一层可以被赋值：

| 写法 | 能改 `pp`（指向） | 能改 `*pp`（一级指针） | 能改 `**pp`（对象） |
| --- | --- | --- | --- |
| `int **pp` | 能 | 能 | 能 |
| `const int **pp` | 能 | 能 | 不能 |
| `int * const *pp` | 能 | 不能 | 能 |
| `int ** const pp` | 不能 | 能 | 能 |
| `const int * const *pp` | 能 | 不能 | 不能 |
| `const int ** const pp` | 不能 | 能 | 不能 |
| `int * const * const pp` | 不能 | 不能 | 能 |
| `const int * const * const pp` | 不能 | 不能 | 不能 |

## 5. 为什么 `int **` 不能直接赋给 `const int **`

一级指针里，`int *` 可以赋给 `const int *`。直觉上二级指针应该也行，但**编译器会拒绝**：

```cpp
int **pp = &pa;
const int **bad = pp;    // 错误：invalid conversion from 'int**' to 'const int**'
```

如果这一句被允许，就能绕过 `const`：

```cpp
const int c = 5;
int *p = nullptr;
const int **pp = &p;    // 假设允许
*pp = &c;               // 合法：*pp 是 const int *，可以指向 c，但这一步让 p 指向了 c
*p = 10;                // p 是 int *，可写，于是修改了 const 对象 c
```

所以规则是：**给最里面的 `int` 加 `const` 时，中间那一层也必须加 `const`**。

```cpp
int **pp = &pa;
const int * const *safe = pp;    // 正确：最里面和中间都加了 const
```

## 6. 常见用法：只读的字符串数组

```cpp
void print_names(const char * const *names, int n);

const char *names[] = {"alice", "bob"};
print_names(names, 2);
```

参数 `const char * const *` 表示函数既不会修改字符串内容，也不会修改数组里的指针。`names` 传入时会自动转换成这个类型，这和第 5 节允许的转换是同一条规则。

## 7. 编译报错演示

示例里的错误写法默认都关着，用 `-D` 打开一个，就能看到编译器报错（每次只开一个）：

| 宏 | 触发的错误写法 | 违反的规则 |
| --- | --- | --- |
| `ERR_P1_WRITE` | `**p1 = 5;` | `const int **` 不能改最终的对象 |
| `ERR_P2_REBIND` | `*p2 = pa;` | `int * const *` 不能改中间的一级指针 |
| `ERR_P3_REBIND` | `p3 = &pb;` | `int ** const` 不能改二级指针自己 |
| `ERR_ADD_CONST_BAD` | `const int **bad = pp;` | `int **` 不能直接转成 `const int **` |

```bash
g++ -DERR_P1_WRITE const_double_pointer.cpp -o const_double_pointer
g++ -DERR_P2_REBIND const_double_pointer.cpp -o const_double_pointer
g++ -DERR_P3_REBIND const_double_pointer.cpp -o const_double_pointer
g++ -DERR_ADD_CONST_BAD const_double_pointer.cpp -o const_double_pointer
```

也可以把源码顶部对应的 `// #define ...` 行取消注释，效果相同。

## 8. 小结

1. 二级指针有三层：`pp`、`*pp`、`**pp`，`const` 有三个位置，各锁一层。
2. `const` 修饰紧挨在它左边的部分：`const int **` 锁对象，`int * const *` 锁一级指针，`int ** const` 锁二级指针自己。
3. 三个位置自由组合，共 8 种。
4. `int **` 不能直接赋给 `const int **`，要加 `const` 就得连中间那层一起加，写成 `const int * const *`。
5. 函数参数里的 `const char * const *` 是最常见的用法。
