// ============================================================
// 课件 2.1：派生类对象的内存布局（验证"基类成员在前，自己的在后"）
//
// 课件里的示意图：
//   B b; 的内存 = A::ma | A::mb | A::mc | B::md
// 本程序把每个成员相对对象首地址的【字节偏移】打印出来，用数字验证这句话。
//
// 关键点：mc 是基类 private，派生类【不可访问】，但它【确实占 4 字节内存】
//   —— "继承下来了，只是不让碰"，这正是课件 2.3 结论 4 的直观证据。
//
// 编译运行：g++ memory_layout.cpp -o memory_layout.exe && memory_layout.exe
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
    cout << "B 对象共 " << sizeof(b) << " 字节，各成员相对首地址的偏移：\n";
    cout << "  A::ma 偏移 " << b.offset_of_ma() << " 字节\n";
    cout << "  A::mb 偏移 " << b.offset_of_mb() << " 字节\n";
    cout << "  A::mc 偏移 " << b.offset_of_mc() << " 字节   <- private 照样占内存\n";
    cout << "  B::md 偏移 " << b.offset_of_md() << " 字节   <- 自己的成员排在最后\n";

    return 0;
}
