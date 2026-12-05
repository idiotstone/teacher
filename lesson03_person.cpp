#include <cstring>
#include <iostream>

class Person {
public:
    Person() : name_(nullptr), age_(0) {
        std::cout << "Default constructor\n";
    }
    Person(const char* name, int age) : name_(nullptr), age_(age) {
        const std::size_t n = std::strlen(name); // 本例仅传入有效 C 字符串
        name_ = new char[n + 1];
        std::strcpy(name_, name);              // 已按 n + 1 分配，含结束符
        std::cout << "Parameterized constructor\n";
    }
    ~Person() {
        delete[] name_;
        std::cout << "Destructor\n";
    }
    Person(const Person&) = delete;            // 暂禁止复制；下节课处理深拷贝
    Person& operator=(const Person&) = delete;
    void show() const {
        std::cout << "name=" << (name_ ? name_ : "(not set)")
                  << " age=" << age_ << '\n';
    }
private:
    char* name_;
    int age_;
};

int main() {
    Person defaultPerson;
    defaultPerson.show();
    {
        Person local("zhang san", 20);
        local.show();
    }
    Person* dynamicPerson = new Person("li si", 21);
    dynamicPerson->show();
    delete dynamicPerson;
    std::cout << "main is about to end\n";
}
