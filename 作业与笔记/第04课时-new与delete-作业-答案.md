# 第04课时 作业答案：new 与 delete

## 基础

### 1. 五种形式申请内存

```cpp
#include <iostream>

int main() {
    int* p1 = new int;                       // 默认初始化：不读取p1指向的值
    int* p2 = new int(20);
    std::cout << *p2 << std::endl;           // 20

    int* p3 = new int[50];                   // 默认初始化：不读取p3中任何元素
    int* p4 = new int[50]();
    std::cout << p4[0] << std::endl;         // 0

    int* p5 = new int[50]{1,2,3,4,5};
    std::cout << p5[0] << " " << p5[4] << " " << p5[5] << std::endl;  // 1 5 0

    delete p1;
    delete p2;
    delete[] p3;
    delete[] p4;
    delete[] p5;
}
```

### 2. free 为何不需要用户传入块长度

`free` 只接收一个指针参数，不需要调用者再告诉它要释放多大的内存块，是因为分配器在实际执行分配时，通常会在返回给用户的地址**附近**（常见做法是紧挨着之前）额外保存一些簿记信息（比如这块内存实际分配的大小）。`free` 被调用时，就是依靠读取这些簿记信息来确定应该释放多大的一块内存。具体这些簿记信息保存在哪里、怎么编码，完全由分配器的**实现**决定，不是语言标准规定的固定布局。

### 3. new int[4]{1,2}

```cpp
int* p = new int[4]{1,2};
// 预测值：p[0]=1, p[1]=2, p[2]=0, p[3]=0（列表里没给的元素做值初始化，为0）
delete[] p;   // 正确释放：数组用 delete[]
```

## 提高

### 4. new (std::nothrow) 判断分配是否成功

```cpp
#include <new>
#include <iostream>

int main() {
    int* small = new (std::nothrow) int[100];
    if (small) {
        small[0] = 1;
        delete[] small;              // 分配成功才释放
    }

    int* huge = new (std::nothrow) int[1000000000000LL];
    if (huge == nullptr) {
        std::cout << "allocation failed, got nullptr" << std::endl;
    } else {
        delete[] huge;
    }
}
```

说明：`new (std::nothrow)` 在分配失败时返回空指针而不是抛异常，所以必须先判断指针是否为空，再决定要不要释放。

### 5. 定位 new 在已有存储上构造

```cpp
#include <new>
#include <iostream>

int main() {
    int n;
    int* p = new (&n) int(50);    // 定位new：在 n 已有的存储上构造，不另行分配
    std::cout << *p << std::endl; // 50

    // delete p;   // 错误：&n 指向栈上既有存储，不是堆分配结果，不能传给 delete
}
```

说明：定位 new 不会另外申请新的存储，而是直接在调用者提供的地址上构造对象，所以这个地址不属于“堆分配”的范畴，不能把它传给 `delete`；`n` 本身是栈上的变量，离开作用域时自动回收。
