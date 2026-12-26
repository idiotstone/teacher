// lesson17_poly.cpp：对照课件 14 第 1—3 页、第 6 页经典问题 2。
// 第 1 段：多态调用——统一接口 ShowAnimalBark，基类指针接收所有派生类对象。
// 第 2 段：虚析构函数——delete 基类指针，派生类析构函数被正确调用。
//          课件第 2 页的非虚析构错误版是未定义行为，只做静态分析，见备案。
// 第 3 段：课件 5.2 经典问题 2：虚函数 + 默认参数——函数体动态绑定
//          （调派生类的实现），默认参数静态绑定（用基类声明的 10）。
#include <iostream>
#include <string>

class Animal {
public:
    explicit Animal(std::string name) : name_(std::move(name)) {}
    virtual ~Animal() = default;      // 虚析构：第 2 段的伏笔
    virtual void bark() const {
        std::cout << "Animal::bark (base default)\n";
    }
protected:
    std::string name_;
};

class Dog : public Animal {
public:
    explicit Dog(std::string name) : Animal(std::move(name)) {}
    void bark() const {               // 重写基类虚函数
        std::cout << name_ << " barks: wang wang wang\n";
    }
};

class Cat : public Animal {
public:
    explicit Cat(std::string name) : Animal(std::move(name)) {}
    void bark() const {
        std::cout << name_ << " barks: miao miao miao\n";
    }
};

class Duck : public Animal {
public:
    explicit Duck(std::string name) : Animal(std::move(name)) {}
    void bark() const {
        std::cout << name_ << " barks: ga ga ga\n";
    }
};

void ShowAnimalBark(const Animal* p) {   // 统一接口：基类指针接收派生类对象
    p->bark();                           // 多态调用：指向谁就调谁重写的版本
}

// ---------- 第 2 段：虚析构 ----------
class Base {
public:
    Base() { std::cout << "Base ctor\n"; }
    virtual ~Base() { std::cout << "Base dtor\n"; }
};

class Derive : public Base {
public:
    Derive() { std::cout << "Derive ctor\n"; }
    ~Derive() { std::cout << "Derive dtor\n"; }   // 基类析构是虚函数，
                                                  // 派生类析构自动成为虚函数
};

// ---------- 第 3 段：经典问题 2（虚函数 + 默认参数） ----------
class QBase {
public:
    QBase() = default;
    virtual void show(int val = 10) {  // 默认参数写在基类声明里
        std::cout << "QBase::show   val=" << val << '\n';
    }
    virtual ~QBase() = default;        // 课件原代码对 new 出的对象 delete
};                                     // 无虚析构是未定义行为，演示版补上

class QDerive : public QBase {
public:
    void show(int val = 20) {          // 覆盖了函数体，默认参数各写各的
        std::cout << "QDerive::show val=" << val << '\n';
    }
};

int main() {
    std::cout << "-- 1. polymorphism: one interface for all derived --\n";
    Dog dog("Ahuang");
    Cat cat("Mimi");
    Duck duck("Tang");
    ShowAnimalBark(&dog);
    ShowAnimalBark(&cat);
    ShowAnimalBark(&duck);

    std::cout << "-- 2. virtual destructor via base pointer --\n";
    Base* p = new Derive();
    delete p;                          // 动态绑定：先 Derive dtor，再 Base dtor

    std::cout << "-- 3. virtual + default argument (classic Q2) --\n";
    QDerive d;
    QBase* q = &d;
    q->show();                         // 调 QDerive::show，val 却是 QBase 的 10
    return 0;
}
