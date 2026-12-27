
# static_cast 与 dynamic_cast

一句话：**`static_cast` 在继承体系里做“向上转换”（派生类指针转基类指针）是安全的，但做“向下转换”（基类指针转派生类指针）时编译器不会检查对象的实际类型，用错了就是隐患；`dynamic_cast` 专门用来做安全的向下转换——它会在运行期检查对象的真实类型，转换失败时指针版本返回 `nullptr`、引用版本抛出异常，而不是悄悄给你一个错误的指针。**

示例源码：[lesson18_casts.cpp](lesson18_casts.cpp)（第 1、2 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "15.继承和多态4/lesson18_casts.cpp" -o lesson18_casts.exe
./lesson18_casts.exe
```

预期输出（节选）：
```
-- 1. static_cast --
static_cast<int>(3.14) = 3
up-cast -> Derived::speak
static down-cast (no check) -> Derived::derivedOnly
-- 2. dynamic_cast (needs virtual function + RTTI) --
p1 -> Derived ok: Derived::derivedOnly
p2 -> Derived fails: nullptr
p3 -> Derived fails: nullptr
reference cast throws: std::bad_cast
```

## 1. static_cast：向上转换安全，向下转换不检查

```cpp
Derived d;
Base* up = static_cast<Base*>(&d);          // 向上：安全，和隐式转换效果一样

Base* bp = &d;
Derived* down = static_cast<Derived*>(bp);  // 向下：能编译，但不检查 bp 实际指向什么
```

`static_cast` 做向上转换（派生类→基类）本来就是语言允许的隐式转换，加不加 `static_cast` 结果一样，一定安全。但做向下转换（基类→派生类）时，`static_cast` **完全依赖程序员自己保证**“这个基类指针实际指向的真的是目标派生类的对象”——编译器不会在运行期帮你检查。这个例子里 `bp` 确实指向一个 `Derived`，所以转换“凑巧是对的”；但如果 `bp` 实际指向的是一个别的类型（比如纯粹的 `Base` 对象，或者另一个兄弟派生类），`static_cast` 照样会让你转换成功，之后访问派生类独有的成员就是在操作不属于这个对象的内存，属于未定义行为。

## 2. dynamic_cast：运行期检查，安全的向下转换

```cpp
Base* p1 = &d;        // p1 实际指向 Derived
Derived* ok = dynamic_cast<Derived*>(p1);   // 成功：返回有效指针

Base b;
Base* p2 = &b;         // p2 实际指向 Base
Derived* fail = dynamic_cast<Derived*>(p2); // 失败：返回 nullptr
```

`dynamic_cast` 在运行期真正检查 `p1`/`p2` 指向的对象到底是什么类型，只有当对象确实是目标类型（或目标类型的派生类）时才会转换成功。失败时——**指针版本返回 `nullptr`**，不会给你一个指向错误内存的“野指针”；可以用 `if (ptr != nullptr)` 判断转换是否成功。

```cpp
try {
    Derived& dr = dynamic_cast<Derived&>(*p2);   // 引用版本失败：抛异常
} catch (const std::bad_cast& e) {
    std::cout << "reference cast throws: " << e.what() << '\n';
}
```

**引用版本**没有“空引用”这种东西可以返回，所以失败时会抛出 `std::bad_cast` 异常——用引用做 `dynamic_cast` 时要准备好处理这个异常（或者确定转换一定会成功才用引用版本）。

## 3. dynamic_cast 的前提：多态类型 + RTTI

```cpp
class Base {
public:
    virtual ~Base() = default;   // 必须至少有一个虚函数
};
```

`dynamic_cast` 依赖运行期类型信息（RTTI），而 RTTI 的前提是这个类至少有一个虚函数（“多态类型”）——如果一个类完全没有虚函数，对它做 `dynamic_cast` 根本编译不过，诊断大意是“source type is not polymorphic”。

## 4. dynamic_cast 有运行时代价，且频繁使用往往提示设计问题

`dynamic_cast` 之所以能在运行期准确判断对象的真实类型，是因为它要利用 RTTI 信息去"查"类型关系（简化理解：沿着继承体系查找目标类型是否是实际类型的某个基类），这比普通的指针转换要多付出一些运行时开销，比 `static_cast`（编译期就决定好，近乎零开销）明显更"重"。更值得关注的不是这点性能开销本身，而是一个更深层的设计信号：**如果代码里频繁需要对基类指针做 `dynamic_cast` 来判断"这到底是哪个具体的派生类"，然后针对不同类型执行不同逻辑，这往往说明本该用虚函数解决的问题，被绕开多态、改用了"运行时判断类型 + 分支处理"的方式**——这正是《多态与统一接口》里提倡的"写一套接口，让它自动适配不同类型"所要避免的反面模式。遇到这种情况，更好的做法通常是回到基类里增加一个新的虚函数，让每个派生类各自实现，而不是在使用方代码里堆砌一串 `dynamic_cast` 判断。当然，`dynamic_cast` 并非完全不该使用——某些场景（比如需要判断"这个通用对象是不是支持某个可选的额外能力"）用它是合理且必要的，这里强调的是"频繁、大量使用"这个信号本身值得警惕，不是说这个工具不能用。

## 5. 练习

1. 写一个函数 `void process(Base* p)`，内部用一串 `if (dynamic_cast<DerivedA*>(p)) {...} else if (dynamic_cast<DerivedB*>(p)) {...}` 来区分不同派生类并执行不同逻辑；再把同样的功能改写成"在 `Base` 里新增一个虚函数，让 `DerivedA`、`DerivedB` 各自实现"，对比两种写法在"新增一种派生类"时各自需要修改多少处代码。
2. 解释：为什么 `dynamic_cast` 要求源类型必须是多态类型（至少有一个虚函数），而 `static_cast` 做向下转换时没有这个要求？

## 6. 小结

1. `static_cast` 做继承体系里的向上转换绝对安全；向下转换时编译器不检查对象实际类型，用错了是未定义行为。
2. `dynamic_cast` 在运行期检查对象的真实类型，专门用来做安全的向下（或兄弟类之间的横向）转换。
3. `dynamic_cast` 失败时，指针版本返回 `nullptr`（要判空），引用版本抛出 `std::bad_cast`（要捕获异常）。
4. `dynamic_cast` 要求源类型是多态类型（至少有一个虚函数），否则编译不过；它比 `static_cast` 有更高的运行时开销。
5. 代码里频繁需要 `dynamic_cast` 来按类型分支处理，往往提示本该用虚函数实现的多态设计被绕开了，值得考虑改回虚函数方案。
