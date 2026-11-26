// ============================================================
// 课件 1.1 / 1.2：组合 —— "A is a part of B"（A 是 B 的一部分）
//
// 生日是人类信息【的一部分】，所以设计为组合：
//   把 Birthday 类的对象，作为 Person 类的【成员变量】。
//
// 组合是类之间更常见的关系（现实中"部分-整体"远多于"是一种"）。
//
// 编译运行：g++ composition.cpp -o composition.exe && composition.exe
// 预期输出：张三，出生日期：2005-3-15
// ============================================================
#include <iostream>
#include <string>
using namespace std;

class Birthday   // 生日（被组合的类）
{
public:
    Birthday(int y, int m, int d) : _year(y), _month(m), _day(d) {}

    void show() const
    {
        cout << _year << "-" << _month << "-" << _day;
    }
private:
    int _year, _month, _day;
};

class Person   // 人类（组合的类）
{
public:
    Person(const string& name, Birthday bd) : _name(name), _birthday(bd) {}

    void show() const
    {
        cout << _name << "，出生日期：";
        _birthday.show();   // 通过成员变量，访问"组合进来"的生日
        cout << endl;
    }
private:
    string _name;
    Birthday _birthday;   // ★ 组合：Birthday 是 Person 的一部分
};

int main()
{
    Birthday bd(2005, 3, 15);
    Person p("张三", bd);
    p.show();

    return 0;
}
