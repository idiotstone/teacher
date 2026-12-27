// 浅拷贝问题：只观察地址是否相同，不会真的执行两次 delete，可安全编译运行
// 编译运行：
//   g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson04_shallow_copy.cpp -o lesson04_shallow_copy.exe
//   ./lesson04_shallow_copy.exe
// 预期输出：
//   a.address() == b.address(): 1
//   a.name()=zhang b.name()=zhang
#include <cstring>
#include <iostream>
using namespace std;

class Raw {
public:
    Raw(const char *name)
    {
        mpName = new char[strlen(name) + 1];
        strcpy(mpName, name);
    }

    // 有意不写拷贝构造函数和赋值运算符，观察编译器生成的默认版本做了什么
    // 本演示不调用 delete：真正删除两次会触发未定义行为，这里只用来观察地址

    const char *name() const { return mpName; }
    const void *address() const { return static_cast<const void *>(mpName); }

private:
    char *mpName;
};

int main()
{
    Raw a("zhang");
    Raw b = a;   // 调用编译器生成的默认拷贝构造函数：按成员复制

    cout << "a.address() == b.address(): " << (a.address() == b.address()) << endl;
    cout << "a.name()=" << a.name() << " b.name()=" << b.name() << endl;

    // 如果 a、b 的析构函数都执行 delete[] mpName，这里会触发重复释放（未定义行为），
    // 所以本演示没有给 Raw 写析构函数，只做地址观察，不涉及资源释放。
    return 0;
}
