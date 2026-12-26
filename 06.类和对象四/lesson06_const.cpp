// lesson06_const.cpp：对照课件 06 第 2—3 页 const 常成员方法。
// const 对象只能调用 const 成员方法；普通对象两者都能调。
// p2.setAge(30) 的编译错误是诊断题，注释保留，取消注释后只编译观察诊断，不运行。
#include <cstring>
#include <iostream>

class Person {
public:
    Person(const char* name, int age) : age_(age) {
        std::strncpy(name_, name, sizeof(name_) - 1);
        name_[sizeof(name_) - 1] = '\0';
    }
    void show() const {          // const 常成员方法：只读成员，this 相当于 const Person*
        std::cout << "name:" << name_ << " age:" << age_ << '\n';
    }
    void setAge(int age) {       // 普通成员方法：可以写成员
        age_ = age;
    }
    int getAge() const { return age_; }
private:
    char name_[32];
    int age_;
};

int main() {
    Person p1("zhang san", 20);
    p1.show();
    p1.setAge(21);               // 普通对象：const 和非 const 方法都能调
    p1.show();

    const Person p2("li si", 22);
    p2.show();                   // const 对象：只能调 const 方法
    // p2.setAge(30);            // 诊断题：const 对象调用非 const 方法，编译错误
    std::cout << p2.getAge() << '\n';
    return 0;
}
