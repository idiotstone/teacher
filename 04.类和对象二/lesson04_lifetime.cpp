// 第 07 课时：this 与对象生存期
// 编译运行：
//   g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson04_lifetime.cpp -o lesson04_lifetime.exe
//   ./lesson04_lifetime.exe
// 预期输出：构造 1/2 -> show -> 内层构造 3 析构 3 -> new/delete 4 -> 到达 main 末尾 -> 析构 2、1
#include <iostream>
using namespace std;

class Trace {
public:
    Trace(int id) : mId(id) { cout << "构造 " << mId << endl; }
    ~Trace() { cout << "析构 " << mId << endl; }

    // this 指向调用本函数的对象：a.show() 中 this 指向 a，b.show() 中 this 指向 b
    void show() const { cout << "show " << this->mId << endl; }

private:
    int mId;
};

int main()
{
    Trace a(1);
    Trace b(2);
    a.show();
    b.show();

    {
        Trace c(3);
    }                           // 内层作用域结束，c 立即析构

    Trace *d = new Trace(4);    // 动态对象：不随作用域结束而销毁
    delete d;                   // 由 delete 触发析构

    cout << "到达 main 末尾" << endl;
    return 0;                   // 局部对象逆序析构：先 b（2），后 a（1）
}
