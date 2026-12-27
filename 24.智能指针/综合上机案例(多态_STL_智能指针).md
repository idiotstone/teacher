
# 综合上机案例：多态 + STL + 智能指针

一句话：**第 30 课时的综合上机参考实现，把课程里学过的几大主线串成了一个完整的小程序：`vector<unique_ptr<Employee>>` 用容器管理一组多态对象的集合、智能指针负责每个对象的生命周期；虚函数实现“按员工类型算工资”的多态；`map` 按部门统计人数和工资；`sort`/`accumulate` 配合 lambda 完成排序和求和——全程没有写一行 `delete`，程序结束时所有对象自动正确析构。**

示例源码：[lesson30_capstone.cpp](lesson30_capstone.cpp)。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "24.智能指针/lesson30_capstone.cpp" -o lesson30_capstone.exe
./lesson30_capstone.exe
```

## 1. 容器存多态对象：vector<unique_ptr<Employee>>

```cpp
class Employee {
public:
    virtual ~Employee() { ... }                 // 虚析构：多态删除的前提（14 课时）
    virtual double monthlyPay() const = 0;       // 纯虚函数：抽象类（14 课时）
    virtual std::string title() const = 0;
    ...
};
class Manager : public Employee { ... };
class Engineer : public Employee { ... };
class Intern : public Employee { ... };

std::vector<std::unique_ptr<Employee>> staff;
staff.push_back(std::make_unique<Manager>("Alice", "R&D", 20000));
```

`staff` 是一个 `vector`，里面存的不是 `Employee` 对象本身（那样会发生[13 课时讲过的对象切片](../13.继承和多态2/继承体系中的类型转换与对象切片.md)），而是指向 `Employee` 及其派生类对象的 `unique_ptr`——容器负责“管理这一组对象的集合”，`unique_ptr` 负责“管理每一个对象各自的生命周期”，两者分工明确。`Employee` 有虚析构函数，通过基类指针（这里是 `unique_ptr<Employee>`）释放派生类对象时，能正确调用到派生类的析构函数。

这个设计正是《24.智能指针选型》第 3 节"先问要不要指针、再问哪种指针"判断链条的具体答案：`staff` 需要容纳不同的派生类型（多态需要指针/引用），所有权上每个员工对象只有 `staff` 这一个所有者（没有共享需求），所以答案自然落在 `unique_ptr`，而不是 `shared_ptr`。

## 2. 虚函数实现多态报表

```cpp
void report(const std::unique_ptr<Employee>& e) {
    std::cout << e->title() << ' ' << e->name() << " pay = " << e->monthlyPay() << '\n';
}
std::for_each(staff.begin(), staff.end(), report);
```

`monthlyPay()`、`title()` 都是纯虚函数，`Manager`/`Engineer`/`Intern` 各自给出不同的实现（经理多拿固定津贴、实习生打五折）——`report` 这个函数只认识 `Employee` 这个基类接口，不需要对每种具体类型写分支判断，这正是[14 课时讲过的多态统一接口](../14.继承和多态3/多态与统一接口.md)的价值。

## 3. map 按部门统计

```cpp
std::map<std::string, int> headcount;
std::map<std::string, double> payroll;
for (const auto& e : staff) {
    headcount[e->dept()] += 1;        // 第一次出现的部门：[] 自动插入 0，再 +1
    payroll[e->dept()] += e->monthlyPay();
}
```

这里的 `[]` 正是[21 课时讲过的“计数场景”](../21.STL关联容器/map与multimap的访问差异.md)：第一次遇到某个部门时，`[]` 自动插入默认值 `0`，再加上当前员工的工资/人数，不需要先判断这个部门存不存在。

## 4. sort + lambda 对智能指针排序

```cpp
std::sort(staff.begin(), staff.end(),
          [](const std::unique_ptr<Employee>& a, const std::unique_ptr<Employee>& b) {
              return a->monthlyPay() < b->monthlyPay();
          });
```

`unique_ptr` 虽然不能拷贝，但可以**移动**——`sort` 内部在交换元素位置时用的是移动操作，而不是拷贝，所以存着 `unique_ptr` 的 `vector` 完全可以正常排序，每个 `unique_ptr`（连同它管理的对象）跟着一起“搬家”到新位置，所有权没有丢失。这里的比较器参数特意写成 `const std::unique_ptr<Employee>&`（引用），而不是按值传 `std::unique_ptr<Employee>`——呼应[05 课时《两条性能优化结论》](../05.类和对象三/两条性能优化结论.md)：`unique_ptr` 本来就不能拷贝，按值传参根本编译不过，这个场景比"性能优化"更进一步，直接是"能不能编译通过"的问题。

## 5. accumulate 求总工资

```cpp
#include <numeric>   // accumulate 要包含这个头（28 课时的坑）
double total = std::accumulate(
    staff.begin(), staff.end(), 0.0,    // 初始值用 0.0，累加器类型是 double
    [](double sum, const std::unique_ptr<Employee>& e) { return sum + e->monthlyPay(); });
```

初始值用 `0.0` 而不是 `0`，保证累加过程使用 `double` 计算，不会因为用 `int` 当累加器而把小数部分截断——这正是[23 课时讲过的那个 accumulate 初始值类型的坑](../23.泛型算法/伪删除与统计(remove_erase_accumulate).md)。

## 6. 全程零 delete，自动析构收尾

程序里没有写任何一个 `delete`——`main` 函数结束时，`staff` 这个 `vector` 本身析构，顺带把里面每一个 `unique_ptr` 都析构掉，每个 `unique_ptr` 析构时又正确调用到对应派生类的虚析构函数。所有权链条清晰，自动完成全部清理工作。

## 7. 回顾整门课的知识脉络：这个案例串起了什么

这个收官案例之所以叫"综合"，是因为它几乎调用了本课从头到尾建立起来的每一层知识——不妨倒着梳理一遍这条脉络：对象的构造/析构（03 课时）是一切的基础；拷贝/资源管理的正确性（04、10 课时）教会了"谁负责释放"这个核心问题该怎么想；继承和多态（12-15 课时）让 `Employee` 体系能用一套接口服务所有具体类型；虚析构函数（14 课时）保证了通过基类指针释放派生类对象时不会出现"只析构一半"的问题；STL 容器和算法（18-23 课时）提供了管理一组对象、排序、统计的现成工具；而智能指针（本课）则是这门课对"资源到底该怎么正确管理"这个贯穿始终的问题给出的最终、最省心的答案——它把前面几十课反复讲过的"构造要配对析构""拷贝要深拷贝""资源要防止泄漏和重复释放"这些原则，封装进了几个小小的、开箱即用的类里，让日常业务代码不再需要每次都从零推导这些规则。

## 8. 小结

1. 容器存一组多态对象，应该存智能指针（如 `unique_ptr<Base>`），而不是对象本身（避免切片）；基类要有虚析构函数；选择 `unique_ptr` 而不是 `shared_ptr`，是因为每个对象只有容器这一个所有者。
2. 虚函数让统一的遍历/统计代码自动适配不同的派生类实现，不需要为每种类型写分支。
3. `unique_ptr` 不能拷贝，但可以移动，因此存有 `unique_ptr` 的容器仍然可以正常参与 `sort` 等需要交换元素的算法；比较器参数必须用引用而不是按值，因为后者根本无法编译。
4. 这类综合案例是把继承多态、STL 容器、泛型算法、lambda、智能指针这些独立知识点，在一个真实场景里组合起来使用的典型练习，也是对整门课"资源管理"这条主线的一次完整回顾。
