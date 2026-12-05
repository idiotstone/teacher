#include <cstring>
#include <iostream>

class Person {
public:
    Person(const char* name = "", int age = 0)
        : name_(new char[std::strlen(name) + 1]), age_(age) {
        std::strcpy(name_, name); // 前置条件：name 是非空的有效 C 字符串
        std::cout << "Constructed " << name_ << '\n';
    }

    Person(const Person& other)
        : name_(new char[std::strlen(other.name_) + 1]), age_(other.age_) {
        std::strcpy(name_, other.name_);
        std::cout << "Copy-constructed " << name_ << '\n';
    }

    Person& operator=(const Person& other) {
        if (this == &other) {
            std::cout << "Self-assignment, unchanged\n";
            return *this;
        }
        // 先分配并复制，成功后才释放旧缓冲区；new 抛异常时原对象保持不变。
        char* fresh = new char[std::strlen(other.name_) + 1];
        std::strcpy(fresh, other.name_);
        delete[] name_;
        name_ = fresh;
        age_ = other.age_;
        std::cout << "Assigned " << name_ << '\n';
        return *this;
    }

    ~Person() {
        std::cout << "Destroyed " << name_ << '\n';
        delete[] name_;
    }

    void rename(const char* value) {
        // 先拷贝数据再释放旧缓冲区，value 即使指向本对象现有名字也可处理。
        char* fresh = new char[std::strlen(value) + 1];
        std::strcpy(fresh, value);
        delete[] name_;
        name_ = fresh;
    }

    const char* name() const { return name_; }
    const char* data() const { return name_; } // 仅供比较地址；不向外释放

private:
    char* name_;
    int age_;
};

int main() {
    Person a("zhang", 20);
    Person b = a;              // 新对象：拷贝构造
    Person c("li", 21);
    c = a;                     // 已有对象：赋值重载
    a.rename("wang");
    std::cout << "a=" << a.name() << " b=" << b.name()
              << " c=" << c.name() << '\n';
    std::cout << "independent buffers: " << (a.data() != b.data()) << '\n';
    c = c;                     // 安全验证自赋值
    Person empty;              // 默认构造也实际分配有效的空字符串
    empty = b;
    std::cout << "empty=" << empty.name() << '\n';
}
