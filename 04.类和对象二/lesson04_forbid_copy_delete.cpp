// 禁止拷贝：现代写法 = delete（C++11 起）
// 编译运行（展示正常构造可用）：
//   g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson04_forbid_copy_delete.cpp -o lesson04_forbid_copy_delete.exe
//   ./lesson04_forbid_copy_delete.exe
// 诊断（只编译，不运行）：取消下面 main() 里的注释后执行
//   g++ -std=c++17 -fsyntax-only lesson04_forbid_copy_delete.cpp
// 预期诊断大意：use of deleted function 'Person::Person(const Person&)'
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

    Person(const Person &src) = delete;
    void operator=(const Person &src) = delete;

    const char *name() const { return mpName; }

private:
    char *mpName;
};

int main()
{
    Person p1("zhang san");
    cout << "p1.name()=" << p1.name() << endl;

    // Person p2 = p1;     // 取消注释：编译错误，使用了已删除的函数
    // Person p3("li si");
    // p3 = p1;             // 取消注释：同样被删除

    return 0;
}
