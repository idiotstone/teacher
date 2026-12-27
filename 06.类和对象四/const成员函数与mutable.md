
# const 成员函数与 mutable

一句话：**在成员函数参数列表后加 `const`，表示这个方法承诺不通过当前对象修改它的普通成员**；`const` 对象只能调用这样的方法，唯一的例外是用 `mutable` 修饰的成员，在 `const` 方法里仍然可以改。

示例源码：[lesson06_const.cpp](lesson06_const.cpp)、[lesson06_mutable.cpp](lesson06_mutable.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson06_const.cpp -o lesson06_const.exe
./lesson06_const.exe
```

预期输出：
```
name:zhang san age:20
name:zhang san age:21
name:li si age:22
22
```

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson06_mutable.cpp -o lesson06_mutable.exe
./lesson06_mutable.exe
```

预期输出：
```
value=42 42
readCount=2
```

![const 成员函数规则](images/const_member_rule.svg)

## 0. 成员方法离不开对象

普通成员方法必须依附一个具体对象才能调用，比如 `p.show()`；像 `Person::show();`（不带对象）这样写是无法编译的——没有对象，就没法确定 `this` 指向谁。`this` 本身的细节见[this指针](../04.类和对象二/this指针.md)。

## 1. const 方法本质上是“this 的类型变了”

```cpp
void show() const { ... }   // const 写在参数列表后面
```

理解 `const` 成员函数最直接的方式，是把它看成隐式的 `this` 参数类型发生了变化：普通成员方法里 `this` 的类型是 `Person*`，而 `const` 成员方法里 `this` 的类型变成了 `const Person*`——“指向 const 对象的指针”。既然 `this` 指向的是一个 const 对象，编译器自然会拒绝任何通过 `this` 修改普通成员的语句，这正是 `const` 方法“不能改”的根本原因，不是什么特殊规则，而是普通的 const 指针规则自然推出的结果。

- 普通对象：既能调用普通方法，也能调用 `const` 方法（因为普通对象可以隐式转成 `const` 对象去看）。
- `const` 对象：**只能**调用 `const` 方法；调用非 `const` 方法会编译报错（示例里 `p2.setAge(30);` 被注释掉，这是诊断题，取消注释只编译观察诊断，不运行）——因为 `const` 对象无法给出一个合法的 `Person*` 类型的 `this`。

## 2. “只能读”的准确范围

`const` 成员方法不能修改当前对象的**普通**成员，但这句话要限定清楚：

- 它仍然可以调用其它 `const` 方法、读取普通成员、调用静态方法。
- 它**不能**调用同一对象的非 `const` 方法（即便那个方法本身没有真的修改数据，编译器也不知道，一律拒绝）——这也是第 1 节“`this` 类型变成 `const Person*`”的直接推论：拿一个 `const Person*` 去调用要求 `Person*` 的方法，类型不匹配。
- 唯一真正的例外是 `mutable` 成员——这是语言专门留的后门，用来处理“逻辑上不算修改对象状态”的场景（比如访问计数、缓存）。

```cpp
mutable int mReadCount;   // mutable：即使在 const 方法里，也允许修改

int getValue() const
{
    ++mReadCount;   // 合法：mReadCount 是 mutable
    // mValue = 0;  // 非法：mValue 是普通成员，const 方法不能改
    return mValue;
}
```

## 3. const 重载：同名方法按对象是否 const 自动选择

C++ 允许同一个成员函数名，根据对象是否 `const` 提供两个不同的重载版本——这在设计需要同时支持“只读视图”和“可修改视图”的容器/代理类时很常见：

```cpp
class Buffer {
public:
    char& at(int i) { return data[i]; }             // 非 const 版本：返回可修改的引用
    const char& at(int i) const { return data[i]; } // const 版本：返回只读引用
private:
    char data[64];
};

Buffer b;
const Buffer& cb = b;
b.at(0) = 'x';     // 调用非 const 版本：可以赋值
// cb.at(0) = 'y'; // 调用 const 版本：返回的是 const char&，不能赋值，编译错误
```

编译器会根据“调用方是不是 const 对象”在这两个重载之间自动选择——普通对象优先匹配非 `const` 版本，`const` 对象只能匹配 `const` 版本。这正是标准库里 `std::vector::operator[]`、`std::string::operator[]` 等接口同时提供 const/非 const 两个版本的原因。

## 4. mutable 的合理用途与误用边界

`mutable` 适合的场景有一个共同特征：这些成员的改变**不影响对象对外表现出来的逻辑状态**，典型例子：

| 用途 | 说明 |
| --- | --- |
| 访问/调用计数 | 如示例 `mReadCount`，调用了几次 `getValue()` 不改变“这个对象的值是什么”这个逻辑状态 |
| 延迟计算的缓存 | 第一次调用某个 const 查询方法时把结果算出来存起来，后面直接返回缓存值，逻辑上仍然是“只读” |
| 互斥锁等同步原语 | 哪怕是在只读方法里，加锁解锁也需要修改锁对象本身的状态 |

`mutable` **不应该**被当作“绕开 const 检查的万能钥匙”——如果一个成员被标成 `mutable` 之后，`const` 方法开始随意修改它、并且这个修改确实会让对象对外看起来的值发生变化（比如直接把 `mutable` 加在 `mValue` 上然后在 `getValue() const` 里修改它返回的值），这就不是“逻辑上的只读”，而是用 `mutable` 掩盖了一个本不该是 `const` 的方法，这种用法是对 `const` 承诺的破坏，应该避免。

## 5. 小结

1. `const` 写在成员函数参数列表后面，其本质是把隐式的 `this` 参数类型从 `Person*` 变成 `const Person*`，由此自然推出“不能改普通成员、不能调非 const 方法”。
2. `const` 对象只能调用 `const` 方法；普通对象两者都能调。
3. 同一个方法名可以提供 const/非 const 两个重载版本，编译器按对象是否 const 自动选择，标准库容器的 `operator[]` 就是这么设计的。
4. “只能读”的例外是 `mutable` 成员，在 `const` 方法里仍然可以修改；但 `mutable` 只应该用在“修改不影响对象逻辑状态”的场景（计数、缓存、锁），不能当作绕开 const 检查的手段。
5. 普通成员方法离不开对象，不能像静态方法那样用 `类名::方法()` 直接调用。
