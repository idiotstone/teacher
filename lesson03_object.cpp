#include <iostream>

class Person {
public:
    Person(int age) : age_(age) {}
    void sing() const { std::cout << "唱歌，年龄 " << age_ << '\n'; }
    void dance() const;
private:
    int age_;
};

void Person::dance() const {
    std::cout << "跳舞，年龄 " << age_ << '\n';
}

int main() {
    Person a(18);
    Person b(20);
    a.sing();
    b.dance();
    Person* c = new Person(21);
    c->sing();
    delete c;
    std::cout << "对象 a 的大小: " << sizeof(a) << " 字节（按本机结果）\n";
}
