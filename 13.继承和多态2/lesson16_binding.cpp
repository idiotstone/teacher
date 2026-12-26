// lesson16_binding.cpp：对照课件 13 第 1—10 页（虚函数与两种绑定）。
// 第 1 段：继承结构中的类型转换只允许“从下到上”（对象、指针、引用）；
//          非虚同名函数：基类指针/引用只能调到基类版本（静态绑定）。
// 第 2 段：virtual 虚函数 + 覆盖：基类指针/引用调到派生类版本（动态绑定）。
// 第 3 段：继承了虚函数但不重写：虚函数表里放的还是基类版本（没有被覆盖）。
//          “签名不同只是隐藏、不是覆盖”的对照代码见备案静态分析：
//          GCC 13 起 -Wall 自带 -Woverloaded-virtual，会直接警告 hidden。
// 注释掉的行是诊断题：取消注释后用 g++ -fsyntax-only 只编译观察诊断，不运行。
#include <iostream>
#include <string>

class Person {                        // 非虚版本
public:
    Person(const std::string& name, int age) : name_(name), age_(age) {}
    void show() const {               // 普通成员函数
        std::cout << "Person::show  name:" << name_
                  << " age:" << age_ << '\n';
    }
protected:
    std::string name_;
    int age_;
};

class Student : public Person {
public:
    Student(const std::string& name, int age, const std::string& id)
        : Person(name, age), id_(id) {}
    void show() const {               // 同名非虚：只是隐藏基类版本，不是覆盖
        std::cout << "Student::show name:" << name_
                  << " age:" << age_ << " id:" << id_ << '\n';
    }
private:
    std::string id_;
};

class VPerson {                       // 虚函数版本
public:
    VPerson(const std::string& name, int age) : name_(name), age_(age) {}
    virtual void show() const {       // 虚函数
        std::cout << "VPerson::show  name:" << name_
                  << " age:" << age_ << '\n';
    }
protected:
    std::string name_;
    int age_;
};

class VStudent : public VPerson {
public:
    VStudent(const std::string& name, int age, const std::string& id)
        : VPerson(name, age), id_(id) {}
    void show() const {               // 与基类同返回值、同函数名、同参数列表：
        std::cout << "VStudent::show name:" << name_   // 覆盖，自动成为虚函数
                  << " age:" << age_ << " id:" << id_ << '\n';
    }
private:
    std::string id_;
};

class NPerson {                       // 继承了虚函数但不重写的版本
public:
    virtual void show() const { std::cout << "NPerson::show\n"; }
};

class NStudent : public NPerson {     // 没有重写 show：vftable 里放的
public:                               // 还是 &NPerson::show
    void ownMethod() const { std::cout << "NStudent::ownMethod\n"; }
};

int main() {
    std::cout << "-- 1. up-cast only (object, pointer, reference) --\n";
    Person per("li si", 18);
    Student stu("zhang san", 20, "S898967755");
    per = stu;                        // 从下到上：允许（只拷贝基类部分）
    // stu = per;                    // 诊断题：从上到下不允许
    std::cout << "after per = stu -> ";
    per.show();                       // 打印 li si：派生类自己的部分没有跟过来
    Person* p2 = &stu;                // 基类指针指向派生类对象：允许
    std::cout << "via Person*  -> ";
    p2->show();                       // 静态绑定：Person::show
    Person& r2 = stu;                 // 基类引用绑定派生类对象：允许
    std::cout << "via Person&  -> ";
    r2.show();                        // 静态绑定：Person::show
    // Student* ps = &per;           // 诊断题：派生类指针不能指向基类对象
    Student* ps = &stu;
    std::cout << "via Student* -> ";
    ps->show();                       // Student::show

    std::cout << "-- 2. virtual + override -> dynamic binding --\n";
    std::cout << "sizeof(Person)=" << sizeof(Person)
              << " sizeof(VPerson)=" << sizeof(VPerson) << " (vfptr)\n";
    VPerson vper("li si", 18);
    VStudent vstu("zhang san", 20, "S898967755");
    VPerson* vp1 = &vper;
    std::cout << "via VPerson*  -> ";
    vp1->show();                      // 指向基类对象：VPerson::show
    VPerson* vp2 = &vstu;
    std::cout << "via VPerson*  -> ";
    vp2->show();                      // 动态绑定：VStudent::show
    VPerson& vr = vstu;
    std::cout << "via VPerson&  -> ";
    vr.show();                        // 动态绑定：VStudent::show

    std::cout << "-- 3. inherited but not overridden --\n";
    NStudent nstu;
    nstu.ownMethod();
    NPerson* np = &nstu;
    std::cout << "via NPerson*  -> ";
    np->show();                       // NPerson::show：表里没有被覆盖，
    return 0;                         // 派生类对象调到的仍是继承来的版本
}
