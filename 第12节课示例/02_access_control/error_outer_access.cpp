// ============================================================
// 预期编译【报错】示例 —— 课件 2.2：外部访问 protected / private 成员
//
// 公有继承下，基类 protected 成员在派生类里仍是 protected：
//   派生类内能访问，main 这样的外部不能访问。
//
// 编译：g++ -c error_outer_access.cpp
// 预期错误：'int A::mb' is protected within this context
//   （把第 22 行注释打开，还可演示 private 的报错）
// ============================================================
#include <iostream>
using namespace std;

class A
{
protected:
    int mb = 22;
private:
    int mc = 33;
};

class B : public A {};

int main()
{
    B b;
    cout << b.mb << endl;   // 错误！！！protected 外部不能访问
    // cout << b.mc << endl;   // 错误！！！private 外部更不能访问（取消注释可现场演示）
    return 0;
}
