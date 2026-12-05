#include <iostream>

class Person {
public:
    Person(int age) : age_(age) {}
    void sing() const { std::cout << "Singing, age " << age_ << '\n'; }
    void dance() const;
private:
    int age_;
};

void Person::dance() const {
    std::cout << "Dancing, age " << age_ << '\n';
}

int main() {
    Person a(18);
    Person b(20);
    a.sing();
    b.dance();
    Person* c = new Person(21);
    c->sing();
    delete c;
    std::cout << "Size of object a: " << sizeof(a) << " bytes (machine-dependent)\n";
}
