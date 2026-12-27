# new 和 delete 的两步拆解

一句话：**`new Type(...)` 其实是两步：①调用 `operator new` 申请一块原始内存（底层通常就是 `malloc`），②在这块内存上调用构造函数；`delete p` 则是反过来的两步：①先调用析构函数，②再调用 `operator delete` 归还内存（底层通常就是 `free`）。**

示例源码：[lesson14_opnew.cpp](lesson14_opnew.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "11.运算符重载3/lesson14_opnew.cpp" -o lesson14_opnew.exe
./lesson14_opnew.exe 2>&1
```

预期输出（节选 `new Test`/`delete` 一段，日志走 stderr，加 `2>&1` 一起看屏幕顺序）：
```
-- new Test / delete --
call operator new,   size = 4
  Test ctor, value = 7
  Test dtor
call sized operator delete, size = 4
```

![new/delete 的两步拆解](images/new_delete_two_steps.svg)

## 1. new 是“开内存”加“建对象”两步

```text
new Test(7)  =  ① operator new(sizeof(Test))  开内存（底层 malloc）
              ② 在这块内存上调用 Test 的构造函数
```

输出里能直接看到这两步的先后顺序：先打印 `call operator new`，再打印 `Test ctor`——内存必须先准备好，构造函数才能往上面写数据。

## 2. delete 是“析构对象”加“还内存”两步，顺序相反

```text
delete p  =  ① 调用 p 的析构函数（先处理对象自己管理的外部资源）
           ② operator delete(p) 归还内存（底层 free）
```

对应输出：先 `Test dtor`，再 `call sized operator delete`——析构函数要在内存被归还**之前**运行，这样它访问自己的成员才是安全的；如果顺序反过来，析构函数访问的就是已经被释放的内存。

## 3. 这解释了之前学过的两个“为什么”

- **为什么 new 失败会抛 bad_alloc**：因为“开内存”这一步（`operator new`）本身可能失败（内存不足），失败时它负责抛出异常，构造函数根本不会被调用。
- **为什么 new 会调用构造函数**：因为“开内存”只是第一步，`new` 表达式本身还包含了第二步——在刚申请到的内存上调用构造函数，这是语言规定的固定流程，不是“顺便”发生的。

## 4. placement new：把两步拆开，手动指定在哪块内存上构造

既然“开内存”和“建对象”是两个独立的步骤，C++ 也提供了一种语法，让你可以跳过第一步、直接在**已经存在的一块内存**上执行第二步——这叫 placement new：

```cpp
#include <new>

alignas(Test) char buffer[sizeof(Test)];   // 先准备一块原始内存，不是对象
Test* p = new (buffer) Test(7);             // 在 buffer 这块内存上原地构造，不重新分配内存
p->~Test();                                  // 必须手动调用析构函数（没有配对的 delete 可用）
// 这里不需要、也不能对 p 调用普通的 delete——因为 buffer 本身不是 operator new 分配出来的
```

`new (buffer) Test(7)` 这种带括号参数的写法就是 placement new：它跳过了调用 `operator new` 申请内存这一步，直接在给定的 `buffer` 地址上调用 `Test` 的构造函数。因为这块内存不是通过 `operator new` 来的，用完之后也不能用 `delete`（那会尝试 `operator delete` 一块并非它分配的内存），只能手动调用析构函数 `p->~Test();` 来完成"两步"里的清理那一半。这正是《08.类模板》提到的"真正的高性能容器会用 placement new 把分配内存和构造对象拆开"所指的语法：容器自己先用更底层的方式申请一整块原始内存，再对需要的位置分别调用 placement new 构造对象，避免了 `new T[n]` 那种"分配的同时强制构造每一个位置"的浪费。这里只需要知道这个语法的存在和用途，不要求在练习里熟练使用。

## 5. delete 一个空指针是安全的

```cpp
Test* p = nullptr;
delete p;   // 合法，什么都不会发生，不会调用析构函数，也不会出错
```

`delete`（以及 `delete[]`）在标准里明确规定：如果指针是 `nullptr`，这次 `delete` 什么都不做，是一个安全的空操作。这个规则在写资源管理类时很有用——比如析构函数里可以放心写 `delete[] mpArr;`，不需要先判断 `if (mpArr != nullptr)` 再决定要不要删，因为就算 `mpArr` 真的是 `nullptr`，这次调用也不会出任何问题。

## 6. 小结

1. `new` 拆成两步：`operator new` 开内存 → 构造函数初始化对象。
2. `delete` 拆成两步（顺序相反）：析构函数清理对象 → `operator delete` 归还内存。
3. 内存和构造是两件独立的事；`operator new` 失败会抛异常并跳过构造，`new` 表达式本身保证构造函数一定会被调用（只要内存申请成功）。
4. placement new 可以跳过分配内存这一步，直接在已有的内存上构造对象，用完后必须手动调用析构函数，不能用 `delete`；这是高性能容器拆分"分配"与"构造"的底层语法基础。
5. `delete`/`delete[]` 一个空指针是标准规定的安全操作，资源管理类的析构函数不需要先判空再决定要不要删。
