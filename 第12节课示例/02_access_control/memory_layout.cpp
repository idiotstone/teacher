// ============================================================
// 课件 2.1：观察当前编译器下的派生类对象内存布局
//
// 课件里的示意图：
//   B b; 的内存 = A::ma | A::mb | A::mc | B::md
// 本程序打印各成员相对对象首地址的字节偏移，观察当前 GCC 的实际布局。
//
// 关键点：mc 是基类 private，派生类【不可直接访问】，但它仍属于 A 基类子对象，
// 因而仍占对象存储。注意：具体偏移和填充是编译器实现细节，不是跨平台承诺。
//
// 编译运行：g++ -std=c++17 memory_layout.cpp -o memory_layout.exe && memory_layout.exe
// ============================================================
#include <iostream>
using namespace std;

class A
{
public:
    int ma = 0xAA;
protected:
    int mb = 0xBB;
private:
    int mc = 0xCC;
public:
    // 教学用"窥探孔"：在类内部才能拿到 private 成员的地址
    int offset_of_mc() const { return (const char*)&mc - (const char*)this; }
};

class B : public A
{
public:
    int md = 0xDD;

    int offset_of_ma() const { return (const char*)&ma - (const char*)this; }
    int offset_of_mb() const { return (const char*)&mb - (const char*)this; }
    int offset_of_md() const { return (const char*)&md - (const char*)this; }
};

int main()
{
    B b;
    cout << "[本机实测：具体偏移由编译器决定]\n";
    cout << "B 对象共 " << sizeof(b) << " 字节，各成员相对首地址的偏移：\n";
    cout << "  A::ma 偏移 " << b.offset_of_ma() << " 字节\n";
    cout << "  A::mb 偏移 " << b.offset_of_mb() << " 字节\n";
    cout << "  A::mc 偏移 " << b.offset_of_mc() << " 字节   <- private 照样占内存\n";
    cout << "  B::md 偏移 " << b.offset_of_md() << " 字节   <- 自己的成员排在最后\n";

    return 0;
}
