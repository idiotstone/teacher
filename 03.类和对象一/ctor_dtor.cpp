// Constructor and destructor: called automatically when an object is created and released.
//
// Compile and run:
//   g++ ctor_dtor.cpp -o ctor_dtor
//   ./ctor_dtor
//
// Expected output:
//   call Person(const char*, int, char): global
//   --- 1. stack object: constructed at the definition ---
//   call Person(const char*, int, char): zhang san
//   name:zhang san age:20 sex:male
//   leaving the block
//   call ~Person(): zhang san
//   --- 2. heap object: destructed by delete ---
//   call Person(const char*, int, char): li si
//   name:li si age:21 sex:female
//   before delete
//   call ~Person(): li si
//   after delete
//   --- 3. destruction order is the reverse of construction ---
//   call Person(const char*, int, char): a
//   call Person(const char*, int, char): b
//   call ~Person(): b
//   call ~Person(): a
//   call ~Person(): global
#include <cstring>
#include <iostream>
using namespace std;

class Person {
public:
    // Constructor: same name as the class, no return value, can be overloaded.
    
    Person(const char *name, int age, char sex)
    {
        cout << "call Person(const char*, int, char): " << name << endl;
        mpName = new char[strlen(name) + 1];
        strcpy(mpName, name);
        mAge = age;
        mSex = sex;
    }

    // Destructor: ~ plus the class name, no return value, no parameters, only one.
    ~Person()
    {
        cout << "call ~Person(): " << mpName << endl;
        delete[] mpName;
        mpName = nullptr;
    }

    void show()
    {
        cout << "name:" << mpName
             << " age:" << mAge
             << " sex:" << (mSex == 0 ? "male" : "female") << endl;
    }

private:
    char *mpName;
    int mAge;
    char mSex;
};

// Global object: constructed before main starts, destructed after main returns.
Person g_p("global", 30, 0);

int main()
{
    cout << "--- 1. stack object: constructed at the definition ---" << endl;
    {
        Person p1("zhang san", 20, 0);
        p1.show();
        cout << "leaving the block" << endl;
    }   // p1 goes out of scope here: the destructor is called

    cout << "--- 2. heap object: destructed by delete ---" << endl;
    Person *p2 = new Person("li si", 21, 1);
    p2->show();
    cout << "before delete" << endl;
    delete p2;      // without delete the destructor never runs and mpName leaks
    cout << "after delete" << endl;

    cout << "--- 3. destruction order is the reverse of construction ---" << endl;
    {
        Person a("a", 1, 0);
        Person b("b", 2, 1);
    }

    return 0;
}
