// ============================================================
// 课件 3.1 / 3.2：派生类对象的构造与析构顺序
//
// 构造：先基类 Person，再派生类 Student
// 析构：先派生类 Student，再基类 Person（与构造严格相反）
// 口诀：先构造后析构，后构造先析构
//
// 注意：派生类构造函数初始化列表里必须【显式调用基类构造函数】：
//   Student(...) : Person(name, age, sex), _id(id) {}
// 不能直接写 _name(name) —— 那不是 Student 自己的成员（见 error_init_base_member.cpp）
//
// 备课提示：课件 3.1 正确版代码写的是 Person(name, age, id)，
//   第三个参数应是 sex（性别），此处照语义修正为 Person(name, age, sex)。
//
// 编译运行：g++ ctor_dtor.cpp -o ctor_dtor.exe && ctor_dtor.exe
// ============================================================
#include <iostream>
#include <string>
using namespace std;

class Person   // 基类
{
public:
    Person(string name, int age, string sex)
        : _name(name), _age(age), _sex(sex)
    {
        cout << "① Person(string, int, string)  构造\n";
    }
    ~Person()
    {
        cout << "④ ~Person()  析构\n";
    }
protected:
    string _name;
    int _age;
    string _sex;
};

class Student : public Person   // 派生类
{
public:
    Student(string name, int age, string sex, string id)
        : Person(name, age, sex)   // ★ 显式调用基类构造函数，初始化继承来的成员
        , _id(id)                  // 自己的成员自己初始化
    {
        cout << "② Student(string, int, string, string)  构造\n";
    }
    ~Student()
    {
        cout << "③ ~Student()  析构\n";
    }
private:
    string _id;   // 学生的学号
};

int main()
{
    cout << "--- 创建 Student 对象 ---\n";
    Student stu("张三", 20, "男", "898967755");
    cout << "--- main 结束，对象离开作用域，开始析构 ---\n";

    return 0;
}
