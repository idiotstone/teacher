#include <iostream>
#include <stdexcept>

class CSeqStack {
public:
    explicit CSeqStack(int size = 20) : data_(nullptr), top_(-1), capacity_(size) {
        if (size <= 0) throw std::invalid_argument("容量必须为正");
        data_ = new int[capacity_];
    }
    ~CSeqStack() { delete[] data_; }
    CSeqStack(const CSeqStack&) = delete;            // 本讲仅演示单个栈
    CSeqStack& operator=(const CSeqStack&) = delete; // 复制留待下节深拷贝

    bool empty() const { return top_ == -1; }
    bool full() const { return top_ == capacity_ - 1; }
    void push(int value) {
        if (full()) throw std::overflow_error("栈已满");
        data_[++top_] = value;
    }
    void pop() {
        if (empty()) throw std::underflow_error("栈为空");
        --top_;
    }
    int top() const {
        if (empty()) throw std::underflow_error("栈为空");
        return data_[top_];
    }
private:
    int* data_;
    int top_;
    int capacity_;
};

int main() {
    CSeqStack st(5);
    std::cout << std::boolalpha << "初始为空: " << st.empty() << '\n';
    st.push(10);
    st.push(20);
    st.push(30);
    std::cout << "栈顶: " << st.top() << '\n';
    st.pop();
    std::cout << "出栈后栈顶: " << st.top() << '\n';
    std::cout << "为空: " << st.empty() << '\n';
    std::cout << "已满: " << st.full() << '\n';
}
