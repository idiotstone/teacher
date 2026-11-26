// ============================================================
// 课件 1.1 / 1.3：继承 —— "A is a kind of B"（A 是 B 的一种）
//
// 学生是人类【的一种】，所以设计为继承：
//   class Student : public Person
// 学生自动复用人类的姓名、年龄等成员 —— 这就是继承带来的代码复用。
//
// 注意两个细节（为后面两节埋伏笔）：
//   1) 基类成员放在 protected：派生类可访问，外部不可访问（见 2.2）
//   2) 派生类构造函数初始化列表里显式调用 Person(name, age)（见 3.1）
//
// 编译运行：g++ inheritance.cpp -o inheritance.exe && inheritance.exe
// 预期输出：姓名：李四，年龄：20，学号：898967755
// ============================================================
#include <iostream>
#include <string>
using namespace std;

class Person   // 基类 / 父类
{
public:
    Person(const string& name, int age) : _name(name), _age(age) {}

    void showBase() const
    {
        cout << "姓名：" << _name << "，年龄：" << _age;
    }
protected:   // protected：派生类可访问，外部不能（呼应课件 2.2）
    string _name;
    int _age;
};

class Student : public Person   // ★ 继承：Student 是 Person 的一种
{
public:
    Student(const string& name, int age, const string& id)
        : Person(name, age), _id(id) {}   // 基类成员由基类构造函数初始化（呼应课件 3.1）

    void show() const
    {
        showBase();   // 直接复用基类的成员函数 —— 继承的代码复用就在这里
        cout << "，学号：" << _id << endl;
    }
private:
    string _id;   // 学生学号
};

int main()
{
    Student s("李四", 20, "898967755");
    s.show();

    return 0;
}
