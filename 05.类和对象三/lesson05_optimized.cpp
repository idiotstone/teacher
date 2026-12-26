// lesson05_optimized.cpp：对照课件 05 第 4—5 页的两条优化结论。
// ①函数参数按引用传递（const Person&），不产生形参对象；
// ②返回值用初始化方式接收（Person p2 = ...），不走赋值。
// 与 lesson05_lifecycle.cpp 的 Person 类相同，只有 main 和函数签名不同。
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

Person GetPersonObject(const Person& p) {   // 优化①：按 const 引用传参
    Person tmpPerson(p.getName(), p.getAge(), p.getSex());
    return tmpPerson;
}

int main() {
    Person p1("zhang san", 20, 0);
    Person p2 = GetPersonObject(p1);        // 优化②：初始化接收，不赋值
    p2.show();
    return 0;
}
