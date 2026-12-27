// 禁止拷贝：旧式写法，拷贝构造函数和赋值运算符声明为 private 且不定义
// 编译运行（展示正常构造可用）：
//   g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson04_forbid_copy_private.cpp -o lesson04_forbid_copy_private.exe
//   ./lesson04_forbid_copy_private.exe
// 诊断（只编译，不运行）：取消下面 main() 里的注释后执行
//   g++ -std=c++17 -fsyntax-only lesson04_forbid_copy_private.cpp
// 预期诊断大意：'Person::Person(const Person&)' is private within this context
#include <cstring>
#include <iostream>
using namespace std;

class Person {
public:
    Person(const char *name)
    {
        mpName = new char[strlen(name) + 1];
        strcpy(mpName, name);
    }
    ~Person() { delete[] mpName; }

    const char *name() const { return mpName; }

private:
    Person(const Person &src);           // 只声明，不定义
    void operator=(const Person &src);   // 只声明，不定义

    char *mpName;
};

int main()
{
    Person p1("zhang san");
    cout << "p1.name()=" << p1.name() << endl;

    // Person p2 = p1;     // 取消注释：编译错误，私有成员不可访问
    // Person p3("li si");
    // p3 = p1;             // 取消注释：同样不可访问

    return 0;
}
