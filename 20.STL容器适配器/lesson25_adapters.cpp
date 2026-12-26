// lesson25_adapters.cpp：对照课件 20 第 1—7 页（stack、queue、priority_queue 与 Top-K）。
// greater<int> 是 <functional> 里的预定义函数对象——它是谁、为什么能当模板参数，第 26 课时讲。
#include <functional>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <vector>

template <typename C>
void print(const char* label, const C& coll) {
    std::cout << label << ": ";
    for (const auto& x : coll) std::cout << x << ' ';
    std::cout << '\n';
}

// 课件第 2—3 页：用 stack 做括号匹配
bool bracketsOk(const std::string& expr) {
    std::stack<char> st;
    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            char top = st.top();
            if ((c == ')' && top != '(') || (c == ']' && top != '[') ||
                (c == '}' && top != '{')) {
                return false;
            }
            st.pop();
        }
    }
    return st.empty();  // 栈空说明所有左括号都配上了对
}

// 课件第 5—6 页：最小堆求最大的 K 个（greater<int> 表示小顶堆）
std::vector<int> topK(const std::vector<int>& nums, std::size_t k) {
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) minHeap.pop();  // 超过 k 个就弹出最小的
    }
    std::vector<int> result;
    while (!minHeap.empty()) {
        result.push_back(minHeap.top());
        minHeap.pop();
    }
    return result;  // 升序：堆顶是第 K 大，最后弹出的是最大值
}

// 课件第 6 页：最大堆求最小的 K 个（默认 less<int> 是大顶堆）
std::vector<int> smallestK(const std::vector<int>& nums, std::size_t k) {
    std::priority_queue<int> maxHeap;
    for (int num : nums) {
        maxHeap.push(num);
        if (maxHeap.size() > k) maxHeap.pop();  // 超过 k 个就弹出最大的
    }
    std::vector<int> result;
    while (!maxHeap.empty()) {
        result.push_back(maxHeap.top());
        maxHeap.pop();
    }
    return result;  // 降序
}

int main() {
    std::cout << "== 1. stack: LIFO ==\n";
    std::stack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);
    std::cout << "top after push 10,20,30: " << s.top() << '\n';
    s.pop();
    std::cout << "top after pop: " << s.top() << " size: " << s.size() << '\n';
    std::cout << "drain: ";
    while (!s.empty()) {
        std::cout << s.top() << ' ';
        s.pop();
    }
    std::cout << '\n';
    std::cout << std::boolalpha;
    std::cout << "brackets \"{[()]}\" ok? " << bracketsOk("{[()]}") << '\n';
    std::cout << "brackets \"{[(])}\" ok? " << bracketsOk("{[(])}") << '\n';
    std::cout << "brackets \"(()\"    ok? " << bracketsOk("(()") << '\n';

    std::cout << "\n== 2. queue: FIFO ==\n";
    std::queue<int> q;
    q.push(10);
    q.push(20);
    q.push(30);
    std::cout << "front: " << q.front() << " back: " << q.back()
              << " size: " << q.size() << '\n';
    q.pop();
    std::cout << "front after pop: " << q.front() << '\n';
    std::cout << "drain: ";
    while (!q.empty()) {
        std::cout << q.front() << ' ';
        q.pop();
    }
    std::cout << '\n';

    std::cout << "\n== 3. priority_queue: max-heap by default ==\n";
    std::priority_queue<int> pq;
    pq.push(5);
    pq.push(2);
    pq.push(8);
    pq.push(1);
    pq.push(9);
    std::cout << "top: " << pq.top() << '\n';
    std::cout << "drain (descending): ";
    while (!pq.empty()) {
        std::cout << pq.top() << ' ';
        pq.pop();
    }
    std::cout << '\n';
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    minHeap.push(5);
    minHeap.push(2);
    minHeap.push(8);
    std::cout << "with greater<int>, top is the smallest: " << minHeap.top() << '\n';

    std::cout << "\n== 4. Top-K with a heap of size k ==\n";
    std::vector<int> nums = {3, 2, 1, 5, 6, 4, 8, 7, 9};
    print("nums", nums);
    print("largest 3 (from min-heap)", topK(nums, 3));
    print("smallest 3 (from max-heap)", smallestK(nums, 3));
    return 0;
}
