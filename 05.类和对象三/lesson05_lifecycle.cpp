// lesson05_lifecycle.cpp：对照课件 05 第 1—3 页的调用顺序分析题。
// 用固定长度的 char 数组存名字，资源安全；重点观察构造/析构的调用顺序。
// 打印的 this 地址随运行变化，只用来区分不同对象。
#include <cstring>
#include <iostream>

class Person {
public:
    Person() : age_(0), sex_(0) {
        name_[0] = '\0';
        std::cout << "call Person() " << this << '\n';
    }
    Person(const char* name, int age, char sex) : age_(age), sex_(sex) {
        std::strncpy(name_, name, sizeof(name_) - 1);
        name_[sizeof(name_) - 1] = '\0';
        std::cout << "call Person(const char*, int, char) " << this << '\n';
    }
    Person(const Person& src) : age_(src.age_), sex_(src.sex_) {
        std::strncpy(name_, src.name_, sizeof(name_));
        name_[sizeof(name_) - 1] = '\0';
        std::cout << "call Person(const Person&) " << this << '\n';
    }
    Person& operator=(const Person& src) {
        std::strncpy(name_, src.name_, sizeof(name_));
        name_[sizeof(name_) - 1] = '\0';
        age_ = src.age_;
        sex_ = src.sex_;
        std::cout << "call operator=(const Person&) " << this << '\n';
        return *this;
    }
    ~Person() {
        std::cout << "call ~Person() " << this << '\n';
    }
    void show() const {
        std::cout << "name:" << name_ << " age:" << age_
                  << " sex:" << (sex_ == 0 ? "male" : "female") << '\n';
    }
    const char* getName() const { return name_; }
    int getAge() const { return age_; }
    char getSex() const { return sex_; }
private:
    char name_[32];
    int age_;
    char sex_;
};

Person GetPersonObject(Person p) {   // 按值传参：形参 p 由实参拷贝构造
    Person tmpPerson(p.getName(), p.getAge(), p.getSex());
    return tmpPerson;                // 返回栈上对象：观察 NRVO
}

int main() {
    Person p1("zhang san", 20, 0);
    Person p2;
    p2 = GetPersonObject(p1);        // 先执行函数，返回值再给 p2 赋值
    p2.show();
    return 0;
}
