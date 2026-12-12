// struct vs class: both define a class, only the default access differs.
//   - default access of members:   struct -> public,  class -> private
//   - default way of inheritance:  struct -> public,  class -> private
//
// Compile and run:
//   g++ struct_vs_class.cpp -o struct_vs_class
//   ./struct_vs_class
//
// To see the compile errors, uncomment a macro below
// or pass it on the command line:
//   g++ -DSHOW_MEMBER_ERROR struct_vs_class.cpp -o struct_vs_class
//   g++ -DSHOW_INHERIT_ERROR struct_vs_class.cpp -o struct_vs_class
//
// Expected output:
//   --- 1. default access of members ---
//   sp.x = 1
//   cp.get() = 2
//   --- 2. struct can define a full class ---
//   name:zhang san age:20
//   --- 3. default access of inheritance ---
//   DerivedByStruct: Base::hello
//   DerivedByClass: Base::hello
#include <iostream>
using namespace std;

// #define SHOW_MEMBER_ERROR
// #define SHOW_INHERIT_ERROR

// ---- 1. default access of members ----
struct SPoint {     // no access specifier: x is public
    int x;
};

class CPoint {      // no access specifier: x is private
    int x;
public:
    void set(int v) { x = v; }
    int get() { return x; }
};

// ---- 2. struct can define a full class ----
// data members, constructor and member functions all work in a struct.
struct Student {
    Student(const char *name, int age) : mName(name), mAge(age) {}
    void show()
    {
        cout << "name:" << mName << " age:" << mAge << endl;
    }

    const char *mName;
    int mAge;
};

// ---- 3. default access of inheritance ----
struct Base {
    void hello() { cout << "Base::hello" << endl; }
};

// The keyword of the derived type decides the default, not the keyword of Base.
struct DerivedByStruct : Base {};   // same as : public Base

class DerivedByClass : Base {       // same as : private Base
public:
    void callHello() { hello(); }   // still usable inside the class
};

int main()
{
    cout << "--- 1. default access of members ---" << endl;
    SPoint sp;
    sp.x = 1;
    cout << "sp.x = " << sp.x << endl;

    CPoint cp;
    cp.set(2);
    cout << "cp.get() = " << cp.get() << endl;
#ifdef SHOW_MEMBER_ERROR
    cp.x = 3;       // error: 'int CPoint::x' is private within this context
#endif

    cout << "--- 2. struct can define a full class ---" << endl;
    Student s("zhang san", 20);
    s.show();

    cout << "--- 3. default access of inheritance ---" << endl;
    DerivedByStruct d1;
    cout << "DerivedByStruct: ";
    d1.hello();     // public inheritance: hello is still public in the derived type

    DerivedByClass d2;
    cout << "DerivedByClass: ";
    d2.callHello();
#ifdef SHOW_INHERIT_ERROR
    d2.hello();     // error: private inheritance, hello is not accessible outside the class
#endif

    return 0;
}
