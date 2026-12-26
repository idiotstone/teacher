// lesson22_vector.cpp：对照课件 08 第 5—9 页，用类模板自实现 Vector
// （_first/_last/_end 三指针 + 二倍扩容），为第 23 课时的标准库 vector 做铺垫。
// 与课件版的差异（修正点）：
// ①补 <cstdlib>（exit 需要）——课件 Vector 段未列任何 include；
// ②课件 reSize 的 newCap = oldCap * 2 在 oldCap==0 时永远是 0，
//   Vector<int> v(0) 之后 push_back 会写出数组边界——补上 0 容量保护；
// ③按本课时要求补 operator[] 和 capacity()，show() 改为 operator[] 下标遍历；
// ④提示消息改英文。operator[] 带越界检查并 exit；标准库 vector 的 [] 不检查
//   （越界是未定义行为），检查并抛异常的是 at()，第 23 课时对照讲。
#include <cstdlib>
#include <iostream>

template<typename T>
class Vector {
public:
    Vector(int size = 1);                  // 初始容量
    ~Vector();
    Vector(const Vector<T>& rhs);          // 拷贝构造：深拷贝
    Vector<T>& operator=(const Vector<T>& rhs);  // 赋值：深拷贝 + 防自赋值

    void push_back(const T& val);          // 末尾添加元素，满则先扩容
    void pop_back();                       // 末尾删除元素
    T back() const;                        // 返回末尾元素的值
    T& operator[](int index);              // 下标访问（带越界检查）
    int size() const;                      // 有效元素个数
    int capacity() const;                  // 总容量
    bool empty() const;
    bool full() const;

private:
    void reSize();                         // 二倍扩容：容器内部行为，私有

private:
    T* _first;   // 底层数组内存的起始地址
    T* _last;    // 末尾有效元素的后继位置（size = _last - _first）
    T* _end;     // 所开内存末尾的后继位置（capacity = _end - _first）
};

// 构造：初始开辟 size 个空间，无元素
template<typename T>
Vector<T>::Vector(int size) {
    _first = new T[size];
    _last = _first;
    _end = _first + size;
}

// 析构：释放堆内存
template<typename T>
Vector<T>::~Vector() {
    delete[] _first;
    _first = _last = _end = nullptr;
}

// 拷贝构造：深拷贝
template<typename T>
Vector<T>::Vector(const Vector<T>& rhs) {
    int cap = rhs._end - rhs._first;
    int sz = rhs._last - rhs._first;
    _first = new T[cap];
    _last = _first + sz;
    _end = _first + cap;
    for (int i = 0; i < sz; ++i)           // 元素级拷贝，走 T 的 operator=
        _first[i] = rhs._first[i];
}

// 赋值重载：防自赋值 + 先释放旧空间再深拷贝
template<typename T>
Vector<T>& Vector<T>::operator=(const Vector<T>& rhs) {
    if (this == &rhs) return *this;
    delete[] _first;
    int cap = rhs._end - rhs._first;
    int sz = rhs._last - rhs._first;
    _first = new T[cap];
    _last = _first + sz;
    _end = _first + cap;
    for (int i = 0; i < sz; ++i)
        _first[i] = rhs._first[i];
    return *this;
}

// 二倍扩容：满了开 2 倍空间，逐元素拷贝，释放旧内存。
// 修正：oldCap==0 时 0*2 恒为 0，扩容等于没扩，push_back 会写出边界
template<typename T>
void Vector<T>::reSize() {
    int oldCap = _end - _first;
    int newCap = (oldCap == 0) ? 1 : oldCap * 2;
    T* newArr = new T[newCap];
    int sz = _last - _first;
    for (int i = 0; i < sz; ++i)
        newArr[i] = _first[i];
    delete[] _first;
    _first = newArr;
    _last = _first + sz;
    _end = _first + newCap;
}

// 尾部插入：满则扩容后写入
template<typename T>
void Vector<T>::push_back(const T& val) {
    if (full())
        reSize();
    *_last = val;
    ++_last;
}

// 尾部删除：空则不操作
template<typename T>
void Vector<T>::pop_back() {
    if (!empty())
        --_last;
}

// 返回最后一个元素
template<typename T>
T Vector<T>::back() const {
    if (empty()) {
        std::cout << "vector empty, cannot take back!" << '\n';
        exit(1);
    }
    return *(_last - 1);
}

// 下标访问：越界打印后以退出码 1 结束
template<typename T>
T& Vector<T>::operator[](int index) {
    if (index < 0 || index >= size()) {
        std::cout << "vector subscript out of range: index=" << index
                  << " size=" << size() << '\n';
        exit(1);
    }
    return _first[index];
}

// 当前有效元素数量
template<typename T>
int Vector<T>::size() const {
    return _last - _first;
}

// 总容量
template<typename T>
int Vector<T>::capacity() const {
    return _end - _first;
}

// 是否为空
template<typename T>
bool Vector<T>::empty() const {
    return _last == _first;
}

// 有效元素顶到容量就是满
template<typename T>
bool Vector<T>::full() const {
    return _last == _end;
}

int main() {
    Vector<int> vec;    // 初始容量 1（课件默认）
    std::cout << "initial: size=" << vec.size()
              << " capacity=" << vec.capacity() << '\n';

    for (int i = 1; i <= 9; ++i) {
        vec.push_back(i);    // 满了自动二倍扩容
        std::cout << "push_back(" << i << "): size=" << vec.size()
                  << " capacity=" << vec.capacity() << '\n';
    }

    std::cout << "elements: ";
    for (int i = 0; i < vec.size(); ++i)
        std::cout << vec[i] << ' ';
    std::cout << '\n';

    vec.pop_back();
    std::cout << "after pop_back: back()=" << vec.back()
              << " size=" << vec.size() << '\n';

    Vector<int> vec2 = vec;    // 拷贝构造：深拷贝
    vec2[0] = 100;             // 改副本不改原件
    std::cout << "vec2[0]=" << vec2[0] << " vec[0]=" << vec[0] << '\n';

    Vector<int> vec3;
    vec3 = vec;                // 赋值重载：深拷贝 + 防自赋值
    std::cout << "vec3: size=" << vec3.size()
              << " capacity=" << vec3.capacity() << '\n';

    // 越界检查：打印后以退出码 1 结束（标准库 vector 的 [] 不检查，是未定义行为）
    vec[99] = 0;
    return 0;
}
