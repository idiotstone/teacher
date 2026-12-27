// 第 07—08 课时：深拷贝构造与赋值
// 编译运行：
//   g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson04_copy.cpp -o lesson04_copy.exe
//   ./lesson04_copy.exe
// 本文件只使用安全的深拷贝实现，不包含浅拷贝崩溃版本。
#include <cstring>
#include <iostream>
using namespace std;

class Person {
public:
    Person() : mName(new char[1])
    {
        mName[0] = '\0';
        cout << "构造" << endl;
    }

    Person(const char *name) : mName(copyStr(name))
    {
        cout << "构造 " << mName << endl;
    }

    // 拷贝构造：参数必须是引用；为新对象分配独立缓冲区
    Person(const Person &other) : mName(copyStr(other.mName))
    {
        cout << "拷贝构造 " << mName << endl;
    }

    // 赋值：先分配复制，再释放旧资源，最后接管；返回 *this 以支持链式赋值
    Person &operator=(const Person &other)
    {
        if (this == &other) {
            cout << "自赋值，保持原状" << endl;
            return *this;
        }
        char *fresh = copyStr(other.mName);  // 1. 先准备新资源
        delete[] mName;                      // 2. 再释放旧资源
        mName = fresh;                       // 3. 接管新资源
        cout << "赋值 " << mName << endl;
        return *this;
    }

    ~Person()
    {
        cout << "析构 " << mName << endl;
        delete[] mName;
    }

    void setName(const char *name)
    {
        char *fresh = copyStr(name);
        delete[] mName;
        mName = fresh;
    }

    const char *getName() const { return mName; }
    const char *data() const { return mName; }

private:
    static char *copyStr(const char *s)
    {
        char *p = new char[strlen(s) + 1];   // 字符串长度加 1 容纳 '\0'
        strcpy(p, s);
        return p;
    }

    char *mName;
};

int main()
{
    Person a("zhang");
    Person b = a;              // 定义新对象：拷贝构造
    Person c("li");
    c = a;                     // 已有对象：赋值运算
    a.setName("wang");         // 修改 a，不影响 b 和 c

    cout << "a=" << a.getName() << " b=" << b.getName() << " c=" << c.getName() << endl;
    cout << "独立缓冲区: " << (a.data() != b.data()) << endl;

    c = c;                     // 自赋值

    Person empty;              // 默认空状态也合法
    empty = b;
    cout << "empty=" << empty.getName() << endl;
    return 0;                  // 逆序析构：empty、c、b、a
}
