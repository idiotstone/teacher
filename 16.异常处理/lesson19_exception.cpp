// lesson19_exception.cpp：对照课件 16 第 1 页 try/catch 基本用法、第 2—3 页标准异常
// 继承体系（runtime_error/logic_error）、第 4—5 页按值/按引用捕获的切片对照，
// 外加呼应第 4 课时"new 失败抛 bad_alloc"的伏笔（它就长在课件第 2 页继承树上）。
// 第 2 段"栈解退"是课件外补充：承接第 1 页"异常处理完程序继续向后执行"那句展开。
// 注意：第 3 段的 catch (BaseException byValue) 是切片教学素材，-Wall 会警告
// [-Wcatch-value=]——这是"别按值捕获"的当堂证据，故意保留，不要改掉。
// 课件第 3—4 页"构造/析构里抛异常"的破坏性示例不放进本文件：C++11 起析构函数
// 默认 noexcept，里面一 throw 就 terminate，课堂只做静态分析（诊断题见备案）。
#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>

// 栈解退的观察哨：构造、析构各报一声，退栈时谁被收走一目了然
class Tracer {
public:
    explicit Tracer(const char* tag) : tag_(tag) {
        std::cout << "  construct " << tag_ << '\n';
    }
    ~Tracer() {
        std::cout << "  destruct " << tag_ << '\n';
    }
private:
    const char* tag_;   // 指向字符串字面量，析构无需善后
};

// 自定义异常体系（对照课件第 4—5 页）：基类报 Base，派生类报 Derived
class BaseException : public std::exception {
public:
    const char* what() const noexcept override { return "Base"; }
};

class DerivedException : public BaseException {
public:
    const char* what() const noexcept override { return "Derived"; }
};

static int safeDivide(int a, int b) {
    if (b == 0) {
        throw std::runtime_error("divide by zero");   // runtime_error 分支：防不住的运行时错误
    }
    return a / b;
}

static void unwindDemo() {
    Tracer outer("outer");
    Tracer inner("inner");
    throw std::logic_error("boom from unwindDemo");   // logic_error 分支：本可预防的逻辑错误
}

int main() {
    std::cout << "-- 1. try/catch：safeDivide 一次成功、一次抛异常 --\n";
    try {
        std::cout << "10 / 2 = " << safeDivide(10, 2) << '\n';
        std::cout << "10 / 0 = " << safeDivide(10, 0) << '\n';
        std::cout << "throw 之后的语句全部跳过，本行永远不打印\n";
    } catch (const std::runtime_error& e) {
        std::cout << "caught runtime_error: " << e.what() << '\n';
    } catch (const std::exception& e) {               // 基类引用兜底：接住其余标准异常
        std::cout << "caught std::exception: " << e.what() << '\n';
    } catch (...) {                                   // 万能兜底：必须殿后
        std::cout << "caught unknown exception\n";
    }
    std::cout << "异常处理完，程序继续向后执行\n";

    std::cout << "-- 2. 栈解退：异常传出前，局部对象按构造逆序析构 --\n";
    try {
        unwindDemo();
    } catch (const std::logic_error& e) {
        std::cout << "caught logic_error: " << e.what() << '\n';
    }

    std::cout << "-- 3. 切片：按值捕获 vs 按引用捕获 --\n";
    try {
        throw DerivedException();
    } catch (BaseException byValue) {   // 按值捕获：派生对象被切成基类，多态丢失
        std::cout << "by value     -> " << byValue.what() << '\n';
    }
    try {
        throw DerivedException();
    } catch (const BaseException& byRef) {   // 按 const 引用捕获：多态还在
        std::cout << "by reference -> " << byRef.what() << '\n';
    }

    std::cout << "-- 4. bad_alloc：第 4 课时的伏笔回收 --\n";
    try {
        // 一次要远超可分配上限的内存（不超过"最大对象尺寸"，编译器不额外警告），
        // operator new 直接抛 bad_alloc——第 4 课时说"new 失败不返回 NULL"就是这里。
        // 想要 malloc 那种"返回 NULL"风格，用第 4 课时讲过的 std::nothrow。
        std::size_t huge = std::numeric_limits<std::size_t>::max() / 4;   // 2^62 字节
        char* p = new char[huge];
        delete[] p;
    } catch (const std::bad_alloc& e) {
        std::cout << "caught bad_alloc: " << e.what() << '\n';
    }

    std::cout << "done\n";
    return 0;
}
