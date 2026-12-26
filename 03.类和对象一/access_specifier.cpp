// Access specifiers: public / private, several sections in one class, struct vs class defaults.
//
// Compile and run:
//   g++ access_specifier.cpp -o access_specifier
//   ./access_specifier
//
// To see the compile error, uncomment "#define SHOW_PRIVATE_ERROR" below
// or pass the macro on the command line:
//   g++ -DSHOW_PRIVATE_ERROR access_specifier.cpp -o access_specifier
//
// Expected output:
//   --- 1. private data, public member functions ---
//   age = 20
//   --- 2. several access sections in one class ---
//   pubA = 1, pubB = 2
//   --- 3. struct members are public by default ---
//   s.x = 5
#include <iostream>
using namespace std;

// #define SHOW_PRIVATE_ERROR

class Person {
public:
    void setAge(int age) { mAge = age; }
    int getAge() { return mAge; }

private:
    int mAge;
};

// The number of access specifiers in one class is not limited.
class Multi {
public:
    int pubA;
private:
    int priA;
public:
    int pubB;
private:
    int priB;
public:
    void init()
    {
        pubA = 1;
        pubB = 2;
        priA = 0;
        priB = 0;
    }
};

struct S {      // struct: members are public by default
    int x;
};

class C {       // class: members are private by default
    int y;
};

int main()
{
    cout << "--- 1. private data, public member functions ---" << endl;
    Person p;
    p.setAge(20);
    cout << "age = " << p.getAge() << endl;
#ifdef SHOW_PRIVATE_ERROR
    p.mAge = 30;    // error: 'int Person::mAge' is private within this context
#endif

    cout << "--- 2. several access sections in one class ---" << endl;
    Multi m;
    m.init();
    cout << "pubA = " << m.pubA << ", pubB = " << m.pubB << endl;

    cout << "--- 3. struct members are public by default ---" << endl;
    S s;
    s.x = 5;
    cout << "s.x = " << s.x << endl;
#ifdef SHOW_PRIVATE_ERROR
    C c;
    c.y = 1;        // error: 'int C::y' is private within this context
#endif

    return 0;
}
