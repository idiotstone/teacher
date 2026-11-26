// ============================================================
// 预期编译【报错】示例 —— 课件 3.1：派生类未显式调用基类构造函数
//
// Person 只有带参构造、没有无参构造；
// Student 的构造函数没写 Person(...)，编译器会去调用 Person() —— 不存在，报错。
//
// 编译：g++ -c error_no_default_ctor.cpp
// 预期错误：no matching function for call to 'Person::Person()'
// ============================================================
#include <string>
using namespace std;

class Person
{
public:
    Person(string name) : _name(name) {}   // 只有带参构造，没有默认构造
protected:
    string _name;
};

class Student : public Person
{
public:
    Student(string id) : _id(id) {}   // 错误！！！没有显式调用 Person(...)，编译器找 Person() 找不到
private:
    string _id;
};

int main()
{
    return 0;
}
