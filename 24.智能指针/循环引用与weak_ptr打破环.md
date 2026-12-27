
# 循环引用与 weak_ptr 打破环

一句话：**如果两个对象分别用 `shared_ptr` 互相指向对方，就算外部不再持有任何一方，两者的引用计数都还卡在 1（互相撑着对方），永远到不了 0——两个对象都不会被析构，造成内存泄漏；解决办法是把其中一侧的 `shared_ptr` 换成 `weak_ptr`，让“互相拥有”的环断掉。**

示例源码：[lesson29_smartptr.cpp](lesson29_smartptr.cpp)（第 4 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "24.智能指针/lesson29_smartptr.cpp" -o lesson29_smartptr.exe
./lesson29_smartptr.exe
```

预期输出（节选第 4 段）：
```
-- 4. cycle: shared leaks / weak fixes --
enter bad scope (shared_ptr cycle)
left bad scope (no ~BadA/~BadB above = leaked)
enter good scope (weak_ptr breaks cycle)
  ~GoodB()
  ~GoodA()
left good scope (both destructors printed above)
```

## 1. 反面教材：两个 shared_ptr 互指，谁也等不到 0

```cpp
struct BadA { std::shared_ptr<BadB> b; ~BadA() { ... } };
struct BadB { std::shared_ptr<BadA> a; ~BadB() { ... } };

{
    auto pa = std::make_shared<BadA>();
    auto pb = std::make_shared<BadB>();
    pa->b = pb;   // BadB 的计数变成 2（pb 本身 + pa->b）
    pb->a = pa;   // BadA 的计数变成 2（pa 本身 + pb->a）
}   // 作用域结束，pa、pb 各自的计数从 2 减到 1——但谁都没有归零
```

离开这段作用域之后，`pa`、`pb` 这两个局部变量本身被销毁了，但 `BadA` 对象和 `BadB` 对象**互相还拿着对方的一份 `shared_ptr`**——`BadA` 的引用计数从“`pa` 本身 + `pb->a`”的 2，减到只剩“`pb->a`”这一份，还是 1，归不了零；`BadB` 同理。从输出能直接看出来：`left bad scope` 之后**没有任何** `~BadA`/`~BadB` 的打印——两个对象都没有被析构，造成了内存泄漏。

## 2. 正面做法：一侧换成 weak_ptr

```cpp
struct GoodA { std::weak_ptr<GoodB> b; ~GoodA() { ... } };   // 弱引用：不计数
struct GoodB { std::weak_ptr<GoodA> a; ~GoodB() { ... } };

{
    auto pa = std::make_shared<GoodA>();
    auto pb = std::make_shared<GoodB>();
    pa->b = pb;   // weak_ptr 绑定，不增加 GoodB 的引用计数
    pb->a = pa;   // 同样不增加 GoodA 的引用计数
}   // 作用域结束：pa、pb 各自唯一的强引用没了，计数归零，正常析构
```

既然 `weak_ptr` 不参与引用计数，`pa->b` 和 `pb->a` 这两份“反向”的引用就不会把“互相拥有”的环绕成死结——作用域结束时，`GoodA`、`GoodB` 各自唯一一份真正的“强引用”（`pa`、`pb` 自己）消失，计数归零，两个对象都能被正常析构。输出里确实看到了 `~GoodB()`、`~GoodA()` 两行。

## 3. 怎么判断哪一侧该用 weak_ptr

不是随便挑一侧改成弱引用就行，要按**领域里真实的所有权关系**来判断：通常“父指向子”是真正的拥有关系，保留 `shared_ptr`；“子指向父”这种反向链接往往只是“知道自己属于谁”，不构成拥有，应该用 `weak_ptr`。设计所有权时要想清楚“谁真正负责谁的生命周期”，而不是看到循环引用随手换一边。

## 4. 这类泄漏比裸指针泄漏更隐蔽

循环引用造成的内存泄漏，比《11.new和delete的两步拆解》那种"忘了写 delete"的裸指针泄漏更容易被忽视，原因在于：使用 `shared_ptr` 的代码里，几乎每一处看起来都"规规矩矩"地在用智能指针管理资源，没有任何一行代码明显违反了"该有的资源管理习惯"——`pa->b = pb;` 和 `pb->a = pa;` 单独拿出来看，都是完全合法、符合惯例的 `shared_ptr` 赋值操作。泄漏的根源不在某一行具体的代码写得不对，而在于**整个所有权设计**出了问题——两个对象的生命周期被相互绑定成了一个死结。这也是为什么本篇反复强调"要按真实的所有权关系设计"，而不是"看到报错/看到内存占用异常再去排查"：循环引用造成的泄漏往往需要专门的内存分析工具（比如检测堆上长期存活、但程序逻辑上早该消失的对象）才能定位，比编译器能直接捕捉到的语法错误隐蔽得多。

## 5. 练习

1. 在 `BadA`/`BadB` 的例子基础上，给两个类都加上一个简单的计数器（在构造函数里 `++count`、析构函数里 `--count`，参考《06.static静态成员》的做法），观察循环引用发生后，这个计数器反映出的"对象永远没有被回收"的现象。
2. 想象一个"文件夹 - 文件"的所有权关系（文件夹拥有它包含的文件，文件可能需要知道自己属于哪个文件夹），用本篇的判断标准，说明文件夹指向文件应该用什么指针、文件指向文件夹应该用什么指针。

## 6. 小结

1. 两个对象互相持有 `shared_ptr` 会形成循环引用：外部不再持有任何一方，两者的计数也都归不了零，导致内存泄漏。
2. 解决办法是把其中一侧改成 `weak_ptr`，让“互相拥有”的环断开。
3. 哪一侧该用 `weak_ptr`，要按真实的所有权关系判断，通常是“反向”的那一侧（比如子指向父）。
4. 这类泄漏比裸指针泄漏更隐蔽，因为每一行代码单独看都符合 `shared_ptr` 的正常用法，问题出在整体的所有权设计，不是某一行具体的语法错误，排查难度更高——这正说明了"设计所有权时先想清楚谁拥有谁"比"出问题后再排查"重要得多。
