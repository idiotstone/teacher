
# lambda 的语法与三种捕获

一句话：**lambda 表达式的完整语法是 `[捕获](参数) mutable -> 返回类型 { 函数体 }`，大多数部分都可以省略；捕获外部变量有“按值”和“按引用”两种方式——按值捕获默认是只读的（除非加 `mutable`，但改的也只是 lambda 内部的一份拷贝，不影响外部变量）；按引用捕获才是真正操作外部的那个变量。**

示例源码：[lesson26_functor_lambda.cpp](lesson26_functor_lambda.cpp)（第 3、4 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "22.函数对象和lambda表达式/lesson26_functor_lambda.cpp" -o lesson26_functor_lambda.exe
./lesson26_functor_lambda.exe
```

预期输出（节选第 3、4 段）：
```
== 3. lambda basics ==
Hello Lambda!
add2(20,30) = 50
sub(50,10) = 40

== 4. captures: value / mutable / reference ==
value capture reads num = 100
inside mutable lambda, num = 200
after mutable lambda, outer num = 100
after reference lambda, outer num = 200
```

## 1. 基本语法

```cpp
auto hello = [] { std::cout << "Hello Lambda!" << '\n'; };        // 无参数，无返回类型标注
auto add2 = [](int a, int b) -> int { return a + b; };              // 显式写返回类型
auto sub = [](int a, int b) { return a - b; };                       // 返回类型自动推导
```

`[捕获]` 是 lambda 必须有的部分（哪怕是空的 `[]`），后面的参数列表、`mutable`、`-> 返回类型` 在很多情况下都可以省略——返回类型通常能从 `return` 语句自动推导出来。

## 2. lambda 的本质：编译器帮你自动生成一个函数对象类

理解 lambda 最关键的一点是：**它不是什么全新的语言机制，而是编译器看到 `[...] (...) {...}` 这种语法，自动帮你生成一个重载了 `operator()` 的匿名类，再创建这个类的一个对象**——本质上和《22.函数对象基础与状态保存》里手写 `struct AddFunctor { ... };` 做的是同一件事，只是 lambda 把"定义一个类 + 创建一个对象"这两步压缩成了一行、不需要写出类名的语法糖。按值捕获的变量 `[num]`，对应生成的匿名类里会有一个 `num` 类型的成员变量，在构造这个匿名类的对象时用捕获时刻的 `num` 值去初始化它——这正是为什么按值捕获的 lambda 默认是只读的：`operator()` 默认是 `const` 成员函数（呼应[06 课时讲过的 const 成员方法](../06.类和对象四/const成员函数与mutable.md)），`const` 方法不能修改普通成员，捕获来的变量正是它的"成员"。理解了这层"lambda = 自动生成的函数对象"的本质，前面几节关于值捕获、mutable、引用捕获的所有规则，都可以用"类的成员变量该怎么处理"这套熟悉的框架重新推导出来，不需要死记硬背。

## 3. 值捕获：默认只读

```cpp
int num = 100;
auto byValue = [num] {
    // num = 200;   // 诊断题：编译错误，值捕获默认只读
    std::cout << num << '\n';
};
```

诊断大意：`assignment of read-only variable 'num'`。

`[num]` 按值捕获，相当于在 lambda 内部悄悄保存了一份 `num` 的**拷贝**——这份拷贝**默认是只读的**，因为 lambda 的 `operator()` 默认是 `const` 成员函数。

## 4. mutable：允许改内部的那份拷贝，但外部变量不受影响

```cpp
auto byMutable = [num]() mutable {
    num = 200;   // 改的是 lambda 内部那份拷贝
    std::cout << "inside mutable lambda, num = " << num << '\n';   // 200
};
byMutable();
std::cout << "after mutable lambda, outer num = " << num << '\n';   // 100：外部没变
```

加上 `mutable` 之后，lambda 内部那份拷贝变得可写——但它修改的始终是**自己内部的副本**，和外面那个原始的 `num` 变量毫无关系。`mutable` 不是把“值捕获”变成“引用捕获”，它只是去掉了值捕获默认只读的限制。对照上面"lambda 等于自动生成的函数对象"这个本质：`mutable` 相当于把自动生成的那个匿名类的 `operator()` 从默认的 `const` 方法变成了非 `const` 方法，仅此而已——这个方法能修改的仍然只是"自己的成员"（也就是捕获来的那份拷贝），不会因此获得修改外部变量的能力。

## 5. 引用捕获：真正操作外部变量

```cpp
auto byRef = [&num] { num = 200; };   // 引用捕获
byRef();
std::cout << num << '\n';   // 200：外部变量真的被改了
```

`[&num]` 按引用捕获，lambda 内部操作的就是外面那个变量本身，修改会直接体现到外部——这是和值捕获最本质的区别。对照自动生成的函数对象模型，引用捕获相当于生成的匿名类里有一个 `int&` 类型的引用成员，绑定到外部的 `num`——引用成员本身不需要 `mutable` 就能"修改它所引用的对象"（引用成员是否 `const` 方法可以访问它和"引用指向的对象是否能被修改"是两回事，这和《06.const成员函数与mutable》里讲过的"const 方法不能改普通成员，但引用/指针成员指向的外部数据不受此限制"是同一条规律，这里不再展开）。

## 6. 一个容易忽视的风险：引用捕获不会延长变量的生命周期

如果一个 lambda 按引用捕获了一个局部变量，而这个 lambda 本身“活得比这个变量还久”（比如把 lambda 存起来，变量所在的函数已经返回了），lambda 内部的引用就会变成悬空引用——访问它是未定义行为。按引用捕获时，要确保 lambda 的生命周期不会超出被捕获变量的生命周期。

## 7. 练习

1. 写一个返回 lambda 的函数，这个 lambda 按引用捕获了函数内部的一个局部变量，在函数外部调用这个返回的 lambda，观察（或分析）会出现什么问题（提示：这是演示悬空引用的危险写法，分析原理即可，不要求必须复现崩溃）。
2. 结合"lambda 等于自动生成的函数对象"这个本质，自己手写一个和 `[num]() mutable { num += 1; return num; }` 等价的函数对象类（包含一个 `int` 成员、一个非 `const` 的 `operator()`），验证两者行为是否一致。

## 8. 小结

1. lambda 完整语法是 `[捕获](参数) mutable -> 返回类型 { 函数体 }`，大部分部分可以省略。
2. lambda 的本质是编译器自动生成一个重载了 `operator()` 的匿名函数对象类，前面所有关于捕获、mutable 的规则都可以用"类的成员变量"这套框架重新理解。
3. 值捕获 `[x]` 默认只读，因为对应生成的 `operator()` 默认是 `const` 成员函数。
4. `mutable` 相当于把生成的 `operator()` 变成非 `const` 方法，允许修改值捕获内部的那份拷贝，但不会影响外部的原始变量。
5. 引用捕获 `[&x]` 相当于生成一个引用类型的成员，真正操作外部变量；要注意不能让 lambda 的生命周期超过被引用变量的生命周期，否则会产生悬空引用。
