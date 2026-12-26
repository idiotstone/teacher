// lesson21_template.cpp：对照课件 07 第 1—5 页。
// 模板类型参数与定义、实例化（显式/隐式推演）、const char* 特例化、非类型参数冒泡排序。
// compareRaw 是不写特例化的对照组，用来看 const char* 不特例化时比较的是地址。
// compare(20, 50.6) 的推演歧义是诊断题，注释保留，取消注释后只编译观察诊断，不运行。
#include <cstring>
#include <iostream>

// （课件第 1 页）函数模板：把类型参数化。注意它只是一个"模子"，
// 本身还不生成任何可调用的函数代码
template<typename T>
bool compare(T a, T b) {
    return a > b;
}

// 对照组：与 compare 一模一样的模板，但永远不写特例化
template<typename T>
bool compareRaw(T a, T b) {
    return a > b;
}

// （课件第 3 页）模板的特例化：const char* 要按内容比较，走 strcmp。
// strcmp 需要 <cstring>（课件代码段未列 include，抄课件时要自己补上）
template<>
bool compare<const char*>(const char* a, const char* b) {
    std::cout << "  [compare<const char*> specialization: strcmp]" << '\n';
    return std::strcmp(a, b) > 0;
}

// （课件第 3—5 页）非类型参数：SIZE 是编译期常量，元素个数编译期就定死
template<typename T, int SIZE>
void BubbleSort(T array[]) {
    for (int i = 0; i < SIZE - 1; ++i) {          // 外层：一共 SIZE-1 轮冒泡
        bool isSwap = false;
        for (int j = 0; j < SIZE - 1 - i; ++j) {  // 内层：每轮末尾 i 个已排好
            if (array[j] > array[j + 1]) {        // 前>后则交换，升序
                T temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                isSwap = true;
            }
        }
        if (!isSwap) break;                       // 本轮无交换代表已有序
    }
}

template<typename T>
void printArray(const T arr[], int size) {
    for (int i = 0; i < size; ++i) std::cout << arr[i] << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << std::boolalpha;

    std::cout << "-- 1. explicit instantiation (courseware p1-2) --" << '\n';
    std::cout << "compare<int>(10, 20)        = " << compare<int>(10, 20) << '\n';
    std::cout << "compare<int>(30, 20)        = " << compare<int>(30, 20) << '\n';
    std::cout << "compare<double>(10.2, 20.8) = " << compare<double>(10.2, 20.8) << '\n';
    std::cout << "compare<char>('a', 'h')     = " << compare<char>('a', 'h') << '\n';

    std::cout << "-- 2. argument deduction (courseware p2-3) --" << '\n';
    // 不写 <double>，编译器根据实参类型推演出要实例化的是 compare<double>
    std::cout << "compare(10.2, 20.8)        = " << compare(10.2, 20.8) << '\n';
    // std::cout << compare(20, 50.6) << '\n';
    // 诊断题：T 从第一个实参推出 int、从第二个推出 double，冲突；
    // 取消注释后用 g++ -fsyntax-only 只编译观察诊断

    std::cout << "-- 3. specialization for const char* (courseware p3) --" << '\n';
    std::cout << "compare(\"hello\", \"world\")  = " << compare("hello", "world") << '\n';
    std::cout << "compareRaw(\"hello\", \"world\") = " << compareRaw("hello", "world") << '\n';
    std::cout << "  address of \"hello\" = " << static_cast<const void*>("hello") << '\n';
    std::cout << "  address of \"world\" = " << static_cast<const void*>("world") << '\n';

    std::cout << "-- 4. non-type parameter (courseware p3-5) --" << '\n';
    int arr[] = {5, 2, 9, 1, 5, 6};
    const int LEN = sizeof(arr) / sizeof(arr[0]);   // LEN 必须是编译期常量
    BubbleSort<int, LEN>(arr);
    std::cout << "after BubbleSort<int, LEN>(arr): ";
    printArray(arr, LEN);
    return 0;
}
