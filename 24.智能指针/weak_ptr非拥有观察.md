
# weak_ptr 非拥有观察

一句话：**`weak_ptr` 可以“看着”一个由 `shared_ptr` 管理的对象，但不增加引用计数，也不会让对象“多活一会儿”——它不能直接解引用，必须先用 `lock()` 临时提升成一个真正的 `shared_ptr` 才能访问；如果对象已经被释放，`lock()` 会返回一个空的 `shared_ptr`。**

示例源码：[lesson29_smartptr.cpp](lesson29_smartptr.cpp)（第 3 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "24.智能指针/lesson29_smartptr.cpp" -o lesson29_smartptr.exe
./lesson29_smartptr.exe
```

预期输出（节选第 3 段）：
```
-- 3. weak_ptr --
count = 1
locked value = 88
resource expired
```

## 1. weak_ptr 绑定不增加计数

```cpp
std::shared_ptr<int> sp = std::make_shared<int>(88);
std::weak_ptr<int> wp = sp;         // 绑定，但计数不变
std::cout << sp.use_count();        // 1：wp 没有把计数变成 2
```

这正是“弱”引用的含义：`weak_ptr` 只是“看着”资源，不参与“谁来决定释放时机”这件事——它既不阻止对象被释放，自己也不会影响引用计数。对照《shared_ptr共享所有权与控制块》里讲过的"控制块同时维护强、弱两套计数"：`weak_ptr` 绑定时增加的是**弱**计数，而不是强计数——这正是它"看着但不拥有"的实现基础。

## 2. 访问之前必须先 lock()

```cpp
// std::cout << *wp;    // 诊断题：weak_ptr 不能直接解引用，编译报错

if (!wp.expired()) {
    std::shared_ptr<int> locked = wp.lock();   // 先提升成 shared_ptr
    std::cout << "locked value = " << *locked << '\n';
}
```

`weak_ptr` 没有重载 `operator*`，不能直接解引用。要访问它“看着”的对象，必须先调用 `lock()`——如果对象还活着，`lock()` 返回一个指向该对象、计数临时加一的 `shared_ptr`；如果对象已经被释放，`lock()` 返回一个空的 `shared_ptr`。

> 更推荐把“判断是否过期”和“拿到所有权”合并成一步：`if (auto s = w.lock()) { ...用 s... }`——单独调用 `expired()` 之后再调用 `lock()`，这两步之间理论上状态还可能发生变化（尤其在多线程场景），直接看 `lock()` 的结果才是最可靠的依据。

## 3. 资源释放后，expired() 变为真

```cpp
sp.reset();                          // 唯一的 shared_ptr 被释放，底层资源析构
if (wp.expired()) std::cout << "resource expired\n";
```

`sp.reset()` 之后，资源的引用计数归零、对象被析构——`wp` 本身没有变化，但它“看”的东西已经没了，`wp.expired()` 变成 `true`。

## 4. weak_ptr 为什么必须"提升"才能用，不能直接给一个"是否还活着"的判断就够了

一个容易产生的疑问是：既然已经有 `expired()` 可以判断对象是否还活着，为什么不能直接解引用（毕竟 `expired()` 说活着就应该真的活着）？这里有一个微妙但关键的时间差问题：在多线程环境下，哪怕 `wp.expired()` 这一刻返回 `false`（对象确实还活着），在这行判断执行完、下一行真正去访问对象之间的极短间隙里，另一个线程完全可能让最后一个 `shared_ptr` 析构，对象瞬间被释放——这时候如果没有 `lock()` 这一步"临时把计数再加一、确保接下来这段时间内对象不会被释放"的保护，直接解引用就会访问到已经被释放的内存。`lock()` 把"检查是否存活"和"获得一份能保证对象在接下来这段代码里不会消失的所有权"合并成一个原子操作，这正是为什么标准设计成"必须先 lock() 再访问"，而不是简单地"问一下活没活着就直接用"。即使在单线程代码里不会遇到这种竞态问题，坚持用 `lock()` 的写法也是更安全、更符合 `weak_ptr` 设计初衷的习惯。

## 5. 练习

1. 构造一个 `shared_ptr` 和对应的 `weak_ptr`，在 `shared_ptr` 还存活时调用 `lock()`，观察返回的 `shared_ptr` 是否让 `use_count()` 临时增加；再让这个 `lock()` 返回的临时 `shared_ptr` 离开作用域，观察计数是否恢复。
2. 用 `weak_ptr` 实现一个简单的"观察者"：一个对象持有若干个指向其它对象的 `weak_ptr`，定期遍历这些 `weak_ptr`、用 `lock()` 跳过已经失效的，只处理仍然存活的——这是 `weak_ptr` 在实际工程中常见的使用模式之一。

## 6. 小结

1. `weak_ptr` 绑定资源不增加引用计数（增加的是弱计数），不参与决定对象何时释放。
2. 不能直接解引用 `weak_ptr`，要用 `lock()` 临时提升成 `shared_ptr` 才能访问；对象已释放时 `lock()` 返回空指针。
3. 推荐用 `if (auto s = w.lock())` 这种一步到位的写法，而不是分开调用 `expired()` 和 `lock()`——这不仅是风格问题，`lock()` 把"检查存活"和"确保接下来访问安全"合并成原子操作，能避免潜在的竞态问题。
4. `weak_ptr` 适合“观察但不拥有”的关系，比如缓存、观察者模式、反向的父子引用。
