#include <iostream>
#include <stdexcept>

class CSeqStack {
public:
    explicit CSeqStack(int size = 20) : data_(nullptr), top_(-1), capacity_(size) {
        if (size <= 0) throw std::invalid_argument("capacity must be positive");
        data_ = new int[capacity_];
    }
    ~CSeqStack() { delete[] data_; }
    CSeqStack(const CSeqStack&) = delete;            // 本讲仅演示单个栈
    CSeqStack& operator=(const CSeqStack&) = delete; // 复制留待下节深拷贝

    bool empty() const { return top_ == -1; }
    bool full() const { return top_ == capacity_ - 1; }
    void push(int value) {
        if (full()) throw std::overflow_error("stack is full");
        data_[++top_] = value;
    }
    void pop() {
        if (empty()) throw std::underflow_error("stack is empty");
        --top_;
    }
    int top() const {
        if (empty()) throw std::underflow_error("stack is empty");
        return data_[top_];
    }
private:
    int* data_;
    int top_;
    int capacity_;
};

int main() {
    CSeqStack st(5);
    std::cout << std::boolalpha << "initially empty: " << st.empty() << '\n';
    st.push(10);
    st.push(20);
    st.push(30);
    std::cout << "top: " << st.top() << '\n';
    st.pop();
    std::cout << "top after pop: " << st.top() << '\n';
    std::cout << "empty: " << st.empty() << '\n';
    std::cout << "full: " << st.full() << '\n';
}
