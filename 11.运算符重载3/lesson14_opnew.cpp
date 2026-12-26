// lesson14_opnew.cpp：对照课件 11 第 1—5 页（new/delete 运算符重载）。
// 全局替换 operator new / operator new[] / operator delete / operator delete[]，
// 每次 new / delete 都打印一行日志，证明 new 底层就是 operator new + malloc。
// 相对课件源码的修正（课上要讲）：
//   1. 课件写 throw new bad_alloc(); 改为 throw std::bad_alloc{};
//      ——new 出来的异常对象本身也在堆上且没人释放，更会在我们自己重载的
//      operator new 里递归；标准写法是直接抛临时对象（需要 #include <new>）；
//   2. operator delete 补 noexcept——C++11 起标准声明带 noexcept，替换定义要保持；
//   3. 另补 C++14 起的“带长度”版本 operator delete(void*, size_t)：g++ 对完整
//      类型优先调用它（delete 表达式把 sizeof 一起传进来）。
// 课件第 4 页 new/delete 混用的两行是未定义行为，本程序**不包含**，
// 混用危害只用 new[] 多请求的字节数（数组 cookie）做静态推算，见 main 末尾。
#include <cstdio>
#include <cstdlib>
#include <new>

// 打印走 stderr：operator new 里再用 std::cout，一旦输出内部需要分配内存，
// 就会递归调回我们自己；fprintf 不碰堆，课堂演示更稳（课件用 cout，此处纠偏）。
void* operator new(std::size_t size) {
    std::fprintf(stderr, "call operator new,   size = %zu\n", size);
    void* p = std::malloc(size);
    if (p == nullptr) {
        throw std::bad_alloc{};           // 修正：课件写的是 throw new bad_alloc();
    }
    return p;
}

void* operator new[](std::size_t size) {
    std::fprintf(stderr, "call operator new[], size = %zu\n", size);
    void* p = std::malloc(size);
    if (p == nullptr) {
        throw std::bad_alloc{};
    }
    return p;
}

void operator delete(void* ptr) noexcept {
    std::fprintf(stderr, "call operator delete\n");
    std::free(ptr);
}

void operator delete(void* ptr, std::size_t size) noexcept {   // C++14 带长度版本
    std::fprintf(stderr, "call sized operator delete, size = %zu\n", size);
    std::free(ptr);
}

void operator delete[](void* ptr) noexcept {
    std::fprintf(stderr, "call operator delete[]\n");
    std::free(ptr);
}

void operator delete[](void* ptr, std::size_t size) noexcept { // C++14 带长度版本
    std::fprintf(stderr, "call sized operator delete[], size = %zu\n", size);
    std::free(ptr);
}

// 课件第 4 页的 Test 类。修正：课件初始化列表写的是 mvalue()，
// 形参 value 根本没用上（mvalue 恒为 0）；应为 mvalue(value)。
class Test {
public:
    Test(int value = 10) : mvalue(value) {
        std::fprintf(stderr, "  Test ctor, value = %d\n", mvalue);
    }
    ~Test() {
        std::fprintf(stderr, "  Test dtor\n");
    }

private:
    int mvalue;
};

int main() {
    std::fprintf(stderr, "-- new int / delete --\n");
    int* p = new int{42};                 // 调 operator new(4)
    std::fprintf(stderr, "*p = %d\n", *p);
    delete p;                             // 调 operator delete（g++ 选带长度版本）

    std::fprintf(stderr, "-- new int[20] / delete[] --\n");
    int* pa = new int[20]{};              // 调 operator new[](80)：20 * 4，没有多余字节
    std::fprintf(stderr, "20 * sizeof(int) = %zu, request matches: no cookie\n",
                 20 * sizeof(int));
    delete[] pa;                          // 调 operator delete[]

    std::fprintf(stderr, "-- new Test / delete --\n");
    Test* t = new Test(7);                // 先 operator new(4)，再构造
    delete t;                             // 先析构，再 operator delete

    std::fprintf(stderr, "-- new Test[3] / delete[] --\n");
    Test* ta = new Test[3];               // operator new[](20) = 3*4 + 8：多出的 8 字节
    std::fprintf(stderr, "3 * sizeof(Test) = %zu, but new[] asked one more chunk\n",
                 3 * sizeof(Test));       // 就是课件第 5 页画的“对象个数”cookie
    delete[] ta;                          // 先析构 3 次，再 operator delete[]
    return 0;
}
