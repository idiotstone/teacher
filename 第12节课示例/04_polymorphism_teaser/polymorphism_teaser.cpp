// ============================================================
// 选讲彩蛋：运行时多态 —— 同一个 Animal 引用，不同对象自己回答
//
// 观察点：
//   1) interview() 只认识 Animal，不需要为 Cat/Dog/Duck 各写一份。
//   2) speak() 加 virtual 后，真正执行哪个版本由对象的实际类型决定。
//   3) override 让编译器帮忙检查：确实重写了基类虚函数。
//
// 口诀：继承让对象“是一家人”，虚函数让对象“说自己的话”。
//
// 编译运行：
//   g++ -std=c++17 -Wall -Wextra -pedantic polymorphism_teaser.cpp -o polymorphism_teaser.exe
// ============================================================
#include <iostream>
#include <string>
using namespace std;

class Animal
{
public:
    explicit Animal(string name) : _name(name) {}

    virtual void speak() const
    {
        cout << _name << "：我是普通动物，台词还没领到。\n";
    }

    virtual ~Animal() = default;

protected:
    string _name;
};

class Cat final : public Animal
{
public:
    Cat() : Animal("猫选手") {}

    void speak() const override
    {
        cout << _name << "：喵！我有九条命，改需求请先排队。\n";
    }
};

class Dog final : public Animal
{
public:
    Dog() : Animal("狗选手") {}

    void speak() const override
    {
        cout << _name << "：汪！protected 骨头，外人不许碰。\n";
    }
};

class Duck final : public Animal
{
public:
    Duck() : Animal("鸭选手") {}

    void speak() const override
    {
        cout << _name << "：嘎！这不是 Bug，这是未写进文档的特性。\n";
    }
};

void interview(const Animal& contestant)
{
    contestant.speak();
}

int main()
{
    Cat cat;
    Dog dog;
    Duck duck;

    cout << "=== 动物园程序员面试 ===\n";
    interview(cat);
    interview(dog);
    interview(duck);

    cout << "\n同一个 interview(const Animal&)，三种对象说出三套台词。\n";
    cout << "这就是运行时多态：看起来都是 Animal，开口却是它自己。\n";

    return 0;
}
