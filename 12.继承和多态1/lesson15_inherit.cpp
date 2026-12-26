// lesson15_inherit.cpp：对照课件 12 第 1—8 页（继承基础）。
// 第 1 段：a part of -> 组合；a kind of -> 继承（Student : public Person）。
// 第 2 段：派生类对象的构造、析构顺序——先基类后派生类，析构顺序相反。
// 第 3 段：三种继承方式下基类成员在派生类内部、外部的访问限定。
// 注释掉的行是诊断题：取消注释后用 g++ -fsyntax-only 只编译观察诊断，不运行。
#include <iostream>
#include <string>

// ---------- 第 1、2 段：组合与继承 ----------
class Engine {                       // a part of：发动机是汽车的一部分
public:
    void start() const { std::cout << "Engine::start\n"; }
};

class Car {
public:
    void start() const {
        std::cout << "Car::start -> ";
        engine_.start();             // 组合复用：Car 的成员对象是 Engine
    }
private:
    Engine engine_;
};

class Person {
public:
    Person(const std::string& name, int age) : name_(name), age_(age) {
        std::cout << "call Person(name, age)\n";
    }
    ~Person() { std::cout << "call ~Person()\n"; }
    void show() const {
        std::cout << "name:" << name_ << " age:" << age_ << '\n';
    }
protected:
    std::string name_;               // protected：派生类里能访问，类外不能
    int age_;
};

class Student : public Person {      // a kind of：学生是人的一种
public:
    Student(const std::string& name, int age, const std::string& id)
        : Person(name, age), id_(id) {           // 初始化列表显式调用基类构造函数
        std::cout << "call Student(name, age, id)\n";
    }
    // 课件第 6 页错误版：派生类不能在初始化列表里直接初始化基类成员。
    // 注释掉上面的构造函数、放开下面这个后，用 g++ -fsyntax-only 观察诊断：
    // Student(const std::string& name, int age, const std::string& id)
    //     : name_(name), age_(age), id_(id) {}
    ~Student() { std::cout << "call ~Student()\n"; }
    void show() const {
        Person::show();                         // 复用从基类继承来的 show
        std::cout << "id:" << id_ << '\n';
    }
private:
    std::string id_;
};

// ---------- 第 3 段：三种继承方式的访问限定 ----------
class A {
public:
    A() : ma(1), mb(2), mc(3) {}
    int ma;
protected:
    int mb;
private:
    int mc;
};

class BPub : public A {              // 公有继承（最常用）
public:
    void inClass() const {
        std::cout << "BPub::inClass  ma=" << ma << " mb=" << mb << '\n';
        // std::cout << mc;         // 诊断题：基类 private 成员，派生类也不能访问
    }
};

class BPro : protected A {           // 保护继承
public:
    void inClass() const {
        std::cout << "BPro::inClass ma=" << ma << " mb=" << mb << '\n';
    }
};

class BPri : private A {             // 私有继承
public:
    void inClass() const {
        std::cout << "BPri::inClass ma=" << ma << " mb=" << mb << '\n';
    }
};

int main() {
    std::cout << "-- 1. a part of -> composition --\n";
    Car car;
    car.start();

    std::cout << "-- 2. a kind of -> Student : public Person --\n";
    {
        std::cout << "(enter scope: construct Student)\n";
        Student stu("zhang san", 20, "S898967755");
        stu.show();
        std::cout << "(leave scope: destruct Student)\n";
    }

    std::cout << "-- 3. member access under three inheritance modes --\n";
    BPub bpub;
    bpub.inClass();
    bpub.ma = 10;                    // public 继承：ma 还是 public，外部可访问
    std::cout << "outside bpub.ma = " << bpub.ma << '\n';
    // bpub.mb = 1;                  // 诊断题：protected 成员外部不能访问
    BPro bpro;
    bpro.inClass();
    // bpro.ma = 1;                  // 诊断题：protected 继承后 ma 在类外不可访问
    BPri bpri;
    bpri.inClass();
    // bpri.ma = 1;                  // 诊断题：private 继承后 ma 在类外不可访问
    std::cout << "sizeof(A)=" << sizeof(A)
              << " sizeof(BPub)=" << sizeof(BPub) << '\n';
    return 0;
}
