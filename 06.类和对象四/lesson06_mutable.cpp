// 第 10 课时补充：const 成员函数与 mutable 成员
// 编译运行：
//   g++ -std=c++17 -Wall -Wextra -pedantic-errors lesson06_mutable.cpp -o lesson06_mutable.exe
//   ./lesson06_mutable.exe
// 预期输出：value=42 42 / readCount=2
#include <iostream>
using namespace std;

class Counter {
public:
    Counter() : mValue(0), mReadCount(0) {}

    void setValue(int v) { mValue = v; }

    // const 成员函数中 this 是 const 指针，不能修改普通成员 mValue
    // 但 mutable 成员允许修改，常用于计数、缓存等"逻辑上不改变对象状态"的场景
    int getValue() const
    {
        ++mReadCount;
        // mValue = 0;   // 取消注释会编译失败：const 函数不能修改普通成员
        return mValue;
    }

    int readCount() const { return mReadCount; }

private:
    int mValue;
    mutable int mReadCount;
};

int main()
{
    Counter c;
    c.setValue(42);

    const Counter &cr = c;     // 通过 const 引用只能调用 const 成员函数
    int v1 = cr.getValue();
    int v2 = cr.getValue();

    cout << "value=" << v1 << " " << v2 << endl;
    cout << "readCount=" << cr.readCount() << endl;
    return 0;
}
