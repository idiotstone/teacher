# this 指针

一句话：**this 是成员函数里一个隐藏的指针参数，指向当前调用该函数的对象**；有了它，同一份代码能在不同对象上访问到各自的数据。

示例源码：[lesson04_lifetime.cpp](lesson04_lifetime.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson04_lifetime.cpp -o lesson04_lifetime.exe
./lesson04_lifetime.exe
```

预期输出：

```
构造 1
构造 2
show 1
show 2
构造 3
析构 3
构造 4
析构 4
到达 main 末尾
析构 2
析构 1
```

![this 指向当前调用对象](images/this_pointer.svg)

## 1. 为什么需要 this

调用 `a.show()` 时，`show()` 内部要知道自己在操作哪个对象的数据。编译器会把调用对象的地址悄悄作为隐藏参数传进去，这个隐藏参数就是 `this`：

```cpp
void show() const { cout << "show " << this->mId << endl; }
```

课件里把它画成显式参数 `show(Person *this)` 只是帮助理解的机制示意，不是能写出来的真实 C++ 语法——`this` 不能声明成普通形参，也不能重新赋值。

## 2. this 的类型和值

- 在非 `const` 成员函数里，`this` 的类型是 `类名 *`；在 `const` 成员函数里是 `const 类名 *`（第 10 课时的 `lesson06_mutable.cpp` 会再细讲）。
- `this` 的值就是调用对象的地址：`a.show()` 里 `this == &a`，`b.show()` 里 `this == &b`。
- `this->member` 和 `member` 在没有同名局部变量时等价，写 `this->` 只是让归属更清楚。

## 3. 没有 this 的情况

静态成员函数不依附于具体对象调用，因此没有 `this`，也不能直接访问非静态成员——第 10 课时 `lesson06_static.cpp` 还会见到。

## 4. 小结

1. `this` 是成员函数里指向调用对象的隐藏指针。
2. 普通成员函数里 `this` 的类型是 `类名 *`，const 成员函数里是 `const 类名 *`。
3. `this` 不能声明成形参，也不能被重新赋值；静态成员函数没有 `this`。
