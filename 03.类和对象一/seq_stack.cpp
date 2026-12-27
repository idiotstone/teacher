// Sequential stack as a class: constructor, destructor, push / pop / top / full / empty.
//
// Compile and run:
//   g++ seq_stack.cpp -o seq_stack
//   ./seq_stack
//
// To see the assertion fail (pop from an empty stack), uncomment
// "#define SHOW_POP_EMPTY_ASSERT" below or pass the macro on the command line:
//   g++ -DSHOW_POP_EMPTY_ASSERT seq_stack.cpp -o seq_stack
//
// Expected output:
//   top = 30
//   after pop, top = 20
//   empty = 0
//   full = 0
//   full = 1
//   pop 60
//   pop 50
//   pop 40
//   pop 20
//   pop 10
//   empty = 1
#include <cassert>
#include <iostream>
using namespace std;

// #define SHOW_POP_EMPTY_ASSERT

class CSeqStack {
public:
    CSeqStack(int size = 20);   // the default value is written only in the declaration
    ~CSeqStack();

    void push(int val);         // push an element
    void pop();                 // pop the top element, no return value
    int top();                  // get the top element
    bool full();                // is the stack full
    bool empty();               // is the stack empty

private:
    int *mpArr;     // elements, allocated on the heap
    int mTop;       // index of the top element: -1 = empty, 0 = only mpArr[0] holds an
                    // element (it is the top), so the element count is mTop + 1
    int mSize;      // capacity of the stack
};

CSeqStack::CSeqStack(int size)
{
    mSize = size;
    mpArr = new int[mSize];
    mTop = -1;      // -1, not 0: index 0 is a valid position, so it cannot mean "empty"
}

CSeqStack::~CSeqStack()
{
    delete[] mpArr;
    mpArr = nullptr;
}

bool CSeqStack::empty()
{
    return mTop == -1;
}

bool CSeqStack::full()
{
    return mTop == mSize - 1;
}

void CSeqStack::push(int val)
{
    assert(!full() && "stack is full");
    mpArr[++mTop] = val;    // move the top up first (-1 -> 0 for the first element), then store
}

void CSeqStack::pop()
{
    assert(!empty() && "stack is empty");
    mTop--;     // the data is not erased, it is just no longer part of the stack
}

int CSeqStack::top()
{
    assert(!empty() && "stack is empty");
    return mpArr[mTop];
}

int main()
{
    CSeqStack st(5);    // capacity 5

    st.push(10);
    st.push(20);
    st.push(30);
    cout << "top = " << st.top() << endl;

    st.pop();
    cout << "after pop, top = " << st.top() << endl;

    cout << "empty = " << st.empty() << endl;
    cout << "full = " << st.full() << endl;

    st.push(40);
    st.push(50);
    st.push(60);
    cout << "full = " << st.full() << endl;

    while (!st.empty()) {
        cout << "pop " << st.top() << endl;
        st.pop();
    }
    cout << "empty = " << st.empty() << endl;

// #ifdef SHOW_POP_EMPTY_ASSERT
    st.pop();       // assertion failed: !empty() && "stack is empty"
// #endif

    return 0;
}
