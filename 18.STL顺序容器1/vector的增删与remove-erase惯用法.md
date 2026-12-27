
# vector 的增删与 remove-erase 惯用法

一句话：**`push_back`/`pop_back` 处理尾部增删，`insert`/`erase` 可以在任意位置插入或删除单个值、多个重复值或一段区间；但要从容器里“删掉所有等于某个值的元素”，不能直接用 `std::remove`——它并不真正改变容器大小，必须配合 `erase` 组成“remove-erase 惯用法”才能真正删除。**

示例源码：[lesson23_vector.cpp](lesson23_vector.cpp)（第 3 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "18.STL顺序容器1/lesson23_vector.cpp" -o lesson23_vector.exe
./lesson23_vector.exe
```

预期输出（节选第 3 段，逐步演变）：
```
after push_back 1,2,3: 1 2 3
after pop_back       : 1 2
insert 0 at begin    : 0 1 2
insert 3x99 at idx 2 : 0 1 99 99 99 2
insert {50,60} at end: 0 1 99 99 99 2 50 60
erase index 1        : 0 99 99 99 2 50 60
erase range [1,4)    : 0 2 50 60
```

## 1. push_back/pop_back：只管尾部

```cpp
v.push_back(1);   // 尾部追加
v.pop_back();      // 删除尾部最后一个元素
```

## 2. insert：可以插单值、多个重复值、一段区间

```cpp
v.insert(v.begin(), 0);             // 在开头插入一个 0
v.insert(v.begin() + 2, 3, 99);     // 在下标 2 处插入 3 个 99
v.insert(v.end(), {50, 60});        // 在末尾插入一段初始化列表
```

## 3. erase：删单个位置，或删一段区间

```cpp
v.erase(v.begin() + 1);                  // 删除下标 1 的那个元素
v.erase(v.begin() + 1, v.begin() + 4);   // 删除 [下标1, 下标4) 这段区间
```

`erase(pos)` 和 `erase(first, last)` 删除之后，都会返回“被删除位置之后那个仍然有效的迭代器”——这个返回值很重要，[19 课时的 vector 迭代器失效规则](../19.STL顺序容器2/vector迭代器失效规则.md)会详细讲为什么。

## 4. 想删掉“所有等于某个值的元素”：remove 不是真的删除

```cpp
std::vector<int> v = {1, 2, 3, 2, 4, 2};

// std::remove 不会改变 v 的大小！
auto newEnd = std::remove(v.begin(), v.end(), 2);
// 执行完之后，[v.begin(), newEnd) 是保留下来的元素（1 3 4），
// 但 v 的 size() 还是 6，newEnd 到 v.end() 之间是“垃圾”数据

v.erase(newEnd, v.end());   // 必须再配一次 erase，才能真正缩小容器
```

`std::remove` 只是把“要保留的元素”往前挪，把“要删除的”留在后面（具体是什么值不作保证），然后返回一个新的逻辑末尾——它本身**不会**调用任何容器的 `erase`，`v.size()` 在 `remove` 之后完全没变。要真正删除，必须紧跟着再调用一次 `v.erase(newEnd, v.end())`，把 `remove` 挪到后面的那些“垃圾”元素真正删掉——这一整套固定搭配就叫 **remove-erase 惯用法**：

```cpp
v.erase(std::remove(v.begin(), v.end(), 2), v.end());   // 标准写法，一行搞定
```

## 5. 为什么 std::remove 被设计成"不真正删除"：算法只认迭代器区间

`std::remove` 这个设计初看起来很反直觉——名字叫"remove"，却不负责真正删除元素，原因在于它属于标准库的通用算法（后续《23.泛型算法》会系统讲），而**通用算法只认识一对迭代器划定的区间，根本不知道这对迭代器背后是哪一种具体的容器**。"删除一个元素、让容器真正变小"这件事，不同容器的实现方式天差地别——`vector` 需要把后面的元素搬到前面来，`list` 只需要调整链表指针——如果 `std::remove` 要真正完成删除，就必须针对每一种容器写不同的底层操作，这违背了"泛型算法应该对所有兼容的容器都用同一份代码"这个设计目标。于是标准库把 `std::remove` 的职责限定在"算法能做的部分"：只在给定的迭代器区间内挪动元素，把需要保留的元素紧凑地排在前面；真正让容器变小这件事，交给容器自己提供的、知道如何正确调整自身内部状态的 `erase` 成员函数来完成。这也是为什么《18.容器为什么不能用memcpy和realloc》里提到的"算法不应该做超出它自己能力范围的事"在这里又一次得到体现——`remove` 老老实实只做"重排"这一件事，"真正删除"必须交给容器自己。

## 6. 练习

1. 单独运行 `std::remove(v.begin(), v.end(), 2)`（不配合 `erase`），分别打印 `v.size()` 和用范围 for 遍历 `v` 的全部内容（包括 `newEnd` 之后的"垃圾"部分），直观感受"remove 没有真正删除"这件事。
2. 用 remove-erase 惯用法从一个 `std::vector<std::string>` 里删除所有内容等于 `"skip"` 的字符串，验证删除后的 `size()` 是否正确减少。

## 7. 小结

1. `push_back`/`pop_back` 处理尾部增删；`insert`/`erase` 可以处理任意位置的单值、多值、区间操作。
2. `erase` 删除后会返回被删除位置之后仍然有效的迭代器，这个返回值要用来接棒后续遍历（后面迭代器失效规则会讲为什么）。
3. `std::remove` 不会真正改变容器大小，只是把元素挪位置；真正删除要配合 `erase` 组成“remove-erase 惯用法”。
4. `std::remove` 之所以不负责真正删除，是因为通用算法只认识迭代器区间、不了解具体容器的内部结构，"真正变小"必须交给容器自己的 `erase` 完成。
