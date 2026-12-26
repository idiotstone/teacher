// lesson06_static.cpp：对照课件 06 第 4—6 页 static 静态成员。
// static 成员变量属于类，所有对象共享，类外初始化；
// static 成员方法没有 this，用 类名:: 调用，只能访问 static 成员。
#include <iostream>

class Person {
public:
    Person() {
        ++count_;
    }
    Person(const Person&) {      // 拷贝构造同样算"诞生一个新对象"
        ++count_;
    }
    ~Person() {
        --count_;
    }
    static void showCount() {    // static 成员方法：没有 this 指针
        std::cout << "Person object count: " << count_ << '\n';
    }
private:
    static int count_;           // static 成员变量：属于类，不属于对象
};

int Person::count_ = 0;          // 必须在类外初始化，注意加上类的作用域

int main() {
    Person::showCount();         // 0：没有对象也能用类名调用
    Person p1;
    Person p2;
    Person::showCount();         // 2
    {
        Person p3(p1);           // 拷贝构造也 +1
        Person::showCount();     // 3
    }                            // p3 离开作用域析构，-1
    Person::showCount();         // 2
    Person* p4 = new Person();   // 堆上对象同样计数
    Person::showCount();         // 3
    delete p4;                   // delete 时析构，-1
    Person::showCount();         // 2
    return 0;
}
