// What is a class: member variables and member functions, defined inside or outside the class.
//
// Compile and run:
//   g++ class_basics.cpp -o class_basics
//   ./class_basics
//
// Expected output:
//   --- 1. member function defined inside the class ---
//   Person is singing!!!
//   --- 2. member function defined outside the class ---
//   Person is dancing!!!
//   --- 3. data members are set and read through member functions ---
//   name:zhang san age:20
#include <cstring>
#include <iostream>
using namespace std;

#define NAME_LEN 50

class Person {
public:
    // Defined inside the class: treated as an inline function automatically.
    void sing()
    {
        cout << "Person is singing!!!" << endl;
    }

    // Only declared here, defined outside the class below.
    void dance();
    void set(const char *name, int age);
    void show();

private:
    char mName[NAME_LEN];
    int mAge;
};   // do not forget the semicolon after the closing brace

// Outside the class the name must carry the class scope Person::
void Person::dance()
{
    cout << "Person is dancing!!!" << endl;
}

void Person::set(const char *name, int age)
{
    strncpy(mName, name, NAME_LEN - 1);
    mName[NAME_LEN - 1] = 0;
    mAge = age;
}

void Person::show()
{
    cout << "name:" << mName << " age:" << mAge << endl;
}

int main()
{
    Person p;

    cout << "--- 1. member function defined inside the class ---" << endl;
    p.sing();

    cout << "--- 2. member function defined outside the class ---" << endl;
    p.dance();

    cout << "--- 3. data members are set and read through member functions ---" << endl;
    p.set("zhang san", 20);
    p.show();

    return 0;
}
