// ============================================================
// 预期编译【报错】示例 —— 课件 3.1：派生类不能自己初始化基类成员
//
// 派生类的初始化列表里只能写【自己的】成员；
// 从基类继承来的 _name 必须由基类构造函数初始化。
//
// 编译：g++ -c error_init_base_member.cpp
// 预期错误：class 'Student' does not have any field named '_name'
// ============================================================
#include <string>
using namespace std;

class Person
{
protected:
    string _name;   // 基类成员
};

class Student : public Person
{
public:
    Student(string name) : _name(name) {}   // 错误！！！_name 是基类的，不是 Student 自己的
};

int main()
{
    return 0;
}
