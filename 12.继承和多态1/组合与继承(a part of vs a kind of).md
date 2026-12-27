# 组合与继承：a part of vs a kind of

一句话：**两个类摆在一起先问一句英文：A 是不是 B 的一部分（a part of）——是就用组合，把 A 的对象作为 B 的成员变量；A 是不是 B 的一种（a kind of）——是才用继承**；满足组合关系的场景远远多于继承，不要一看到两个类有关系就往继承上套。

示例源码：[lesson15_inherit.cpp](lesson15_inherit.cpp)（第 1、2 段）。

```bash
g++ -std=c++17 -Wall -Wextra -pedantic-errors "12.继承和多态1/lesson15_inherit.cpp" -o lesson15_inherit.exe
./lesson15_inherit.exe
```

预期输出（节选前两段）：
```
-- 1. a part of -> composition --
Car::start -> Engine::start
-- 2. a kind of -> Student : public Person --
(enter scope: construct Student)
call Person(name, age)
call Student(name, age, id)
name:zhang san age:20
id:S898967755
(leave scope: destruct Student)
call ~Student()
call ~Person()
```

## 1. a part of → 组合

```cpp
class Engine {
public:
    void start() const { std::cout << "Engine::start\n"; }
};

class Car {
public:
    void start() const {
        std::cout << "Car::start -> ";
        engine_.start();        // Car 自己不实现启动，转手调成员对象的方法
    }
private:
    Engine engine_;             // 发动机是汽车的一部分
};
```

“发动机是汽车的一部分”——这是 **a part of** 关系，设计上让 `Car` 拥有一个 `Engine` 类型的成员变量，需要用到发动机的能力时，直接调用这个成员对象的方法（“组合复用”）。输出 `Car::start -> Engine::start` 正体现了这种“转手调用”。

## 2. a kind of → 继承

```cpp
class Person { ... };
class Student : public Person { ... };   // 学生是人的一种
```

“学生是人的一种”——这是 **a kind of** 关系，设计上让 `Student` 继承 `Person`：`Student` 拥有 `Person` 的所有特征，又多出自己独有的东西（比如学号）。

## 3. 冒号读作“继承自”，方向别搞反

```cpp
class Student : public Person { ... };
```

`:` 后面跟的是**被继承**的那个类：`Student` 继承自 `Person`，`Person` 是基类（父类），`Student` 是派生类（子类）。描述这行代码时要说“Student 继承 Person”或者“Student 是 Person 的派生类”——不要说反方向（比如说成“Person 继承了 Student”），这是最容易口误也最容易在笔试中出错的点。

## 4. 哪种关系更常见

满足“a part of”（组合）的场景，比满足“a kind of”（继承）的场景要多得多。看到两个类有某种联系时，先问自己这句英文判断句：是“是一种”，还是“是一部分”——只有真正的“是一种”关系才适合用继承，不要因为“用着方便”就随手继承。

## 5. 一个更严格的判断标准：里氏替换原则（了解）

除了“是不是一种”这个直觉判断句，还有一条更严格、也更不容易被表面现象迷惑的判断标准，叫“里氏替换原则”（Liskov Substitution Principle）：**如果 `Derived` 真的是 `Base` 的一种，那么程序里任何用到 `Base` 对象的地方，换成一个 `Derived` 对象，都应该照样能正常工作，不会出现意外的行为错误**。这条原则能帮忙识破一些"表面上像 a kind of，实际上并不是"的陷阱——教科书里经典的例子是"正方形是不是矩形的一种"：几何上正方形确实是一种特殊的矩形，但如果 `Rectangle` 提供了"分别设置宽和高"的方法（`setWidth`、`setHeight` 互不影响），`Square` 为了维持"宽高必须相等"这条自己的约束，就不得不让 `setWidth` 偷偷也改掉高——这时候把一个 `Square` 对象传给期待 `Rectangle` 的代码，设置宽之后再读高，得到的结果就和一般的 `Rectangle` 不一样，违反了里氏替换原则，说明用继承表达"正方形是矩形的一种"并不总是合适。这条原则是本课"a kind of"直觉判断句的一个更严谨的补充，有兴趣可以多留意后续遇到的继承设计是否经得起这个检验。

## 6. 组合不是“退而求其次”，而是更常用的首选

不少初学者会把继承当成“更高级”的技巧，遇到能用组合也能用继承的场景就倾向于选继承——这是一个需要纠正的直觉。组合的耦合更松：`Car` 只需要知道 `Engine` 对外公开了哪些方法，不需要关心 `Engine` 内部是怎么实现的，`Engine` 的实现细节变化通常不会波及 `Car`；而继承会让派生类和基类在实现层面绑得更紧（后续《13.继承和多态2》会讲到，基类实现细节的变化有时会意外影响派生类）。工程界常说的"组合优于继承"（composition over inheritance）正是这个意思：默认先考虑组合，只有确认是真正的"a kind of"关系（最好还能通过里氏替换原则的检验）时，才选择继承。

## 7. 练习

1. 判断下面几对关系，分别说明应该用组合还是继承，并说出判断依据：`Computer` 和 `CPU`；`Dog` 和 `Animal`；`Stack`（用数组实现的栈）和 `Array`。
2. 用里氏替换原则重新审视“Square 继承 Rectangle”的例子：写出 `Rectangle` 的 `setWidth`/`setHeight` 方法，以及一段"传入任意 `Rectangle&`，设置宽为 5、高为 10，再验证面积等于 50"的测试代码，说明如果传入的是一个为了维持正方形约束而重写了 `setWidth` 的 `Square` 对象，这段测试会得到什么样的意外结果。

## 8. 小结

1. 两个类的关系先用英文判断句区分：“a part of”（是一部分）用组合；“a kind of”（是一种）用继承。
2. 组合是把一个类的对象作为另一个类的成员变量，通过转手调用复用功能，而且耦合通常比继承更松。
3. `class B : public A` 读作“B 继承 A”：A 是基类，B 是派生类，方向不要说反。
4. 满足组合关系的场景远多于继承，不要看到两个类有关系就直接继承；里氏替换原则可以作为判断"是不是真的 a kind of"的更严格标准。
5. 工程界"组合优于继承"的原则，建议默认先考虑组合，只有确认是真正的 a kind of 关系时才用继承。
