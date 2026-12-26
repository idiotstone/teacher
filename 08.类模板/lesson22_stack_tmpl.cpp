// lesson22_stack_tmpl.cpp：对照课件 08 第 1—5 页，把第 6 课时的顺序栈改成类模板。
// 成员方法全部类外定义，练习 template<typename T> + CSeqStack<T>:: 的写法。
// 与课件版的差异：①补 <cstdlib>（exit 需要，课件代码段未列 include）；
// ②课件第 1 页声明 int top()、第 3 页实现是 T top()，以 T top() 为准；
// ③课件第 1 页 operator= 声明为 void、第 3 页实现返回 CSeqStack<T>&，以引用版本为准；
// ④提示消息改英文便于终端显示（含义与课件中文消息一致）。
// CSeqStack st(5);（缺 <T>）的编译错误是诊断题，注释保留，取消注释后只编译观察诊断。
#include <cstdlib>
#include <iostream>

template<typename T>
class CSeqStack {
public:
    CSeqStack(int size = 20);
    ~CSeqStack();
    CSeqStack(const CSeqStack<T>& rhs);
    CSeqStack<T>& operator=(const CSeqStack<T>& rhs);

    void push(const T val);
    void pop();
    T top() const;
    bool full() const;
    bool empty() const;

private:
    T* mpArr;    // 存储栈元素的数组
    int mTop;    // 栈顶位置
    int mSize;   // 栈的大小
};

// 构造：开辟数组，初始空栈 mTop=-1
template<typename T>
CSeqStack<T>::CSeqStack(int size) {
    mSize = size;
    mpArr = new T[mSize];
    mTop = -1;
}

// 析构：释放堆数组
template<typename T>
CSeqStack<T>::~CSeqStack() {
    delete[] mpArr;
    mpArr = nullptr;
}

// 拷贝构造：深拷贝，逐个拷贝有效元素
template<typename T>
CSeqStack<T>::CSeqStack(const CSeqStack<T>& rhs) {
    mSize = rhs.mSize;
    mTop = rhs.mTop;
    mpArr = new T[mSize];
    for (int i = 0; i <= mTop; ++i)
        mpArr[i] = rhs.mpArr[i];
}

// 赋值重载：防自赋值 + 先释放旧空间再深拷贝
template<typename T>
CSeqStack<T>& CSeqStack<T>::operator=(const CSeqStack<T>& rhs) {
    if (this == &rhs) return *this;
    delete[] mpArr;
    mSize = rhs.mSize;
    mTop = rhs.mTop;
    mpArr = new T[mSize];
    for (int i = 0; i <= mTop; ++i)
        mpArr[i] = rhs.mpArr[i];
    return *this;
}

// 入栈：栈未满才插入
template<typename T>
void CSeqStack<T>::push(const T val) {
    if (full()) {
        std::cout << "stack full, push failed!" << '\n';
        return;
    }
    mpArr[++mTop] = val;
}

// 出栈：栈非空才 mTop--
template<typename T>
void CSeqStack<T>::pop() {
    if (empty()) {
        std::cout << "stack empty, pop failed!" << '\n';
        return;
    }
    mTop--;
}

// 取栈顶元素
template<typename T>
T CSeqStack<T>::top() const {
    if (empty()) {
        std::cout << "stack empty, cannot take top!" << '\n';
        exit(1);
    }
    return mpArr[mTop];
}

// 判断满：栈顶顶到数组末尾
template<typename T>
bool CSeqStack<T>::full() const {
    return mTop == mSize - 1;
}

// 判断空：栈顶还停在 -1
template<typename T>
bool CSeqStack<T>::empty() const {
    return mTop == -1;
}

int main() {
    // 类模板名字不是类型名：必须先实例化出 CSeqStack<int> 才能定义对象
    CSeqStack<int> st(5);
    st.push(10);
    st.push(20);
    st.push(30);
    std::cout << "stack top: " << st.top() << '\n';

    CSeqStack<int> st2 = st;    // 拷贝构造
    st2.pop();
    std::cout << "st2 top: " << st2.top() << '\n';

    CSeqStack<int> st3;         // 默认 20 大小
    st3 = st;                   // 赋值重载
    std::cout << "st3 top: " << st3.top() << '\n';

    // 同一套类模板，换个类型就实例化出另一组模板类
    CSeqStack<double> sd(3);
    sd.push(1.5);
    sd.push(2.5);
    std::cout << "double stack top: " << sd.top() << '\n';

    // CSeqStack st(5);   // 诊断题：类模板名字不能直接当类型用，缺模板实参
    return 0;
}
