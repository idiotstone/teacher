// What is an object: global, stack and heap objects; calling member functions with . and ->.
//
// Compile and run:
//   g++ object_usage.cpp -o object_usage
//   ./object_usage
//
// To see the compile error of calling a member function through the class name,
// uncomment "#define SHOW_CALL_BY_CLASS_ERROR" below or pass it on the command line:
//   g++ -DSHOW_CALL_BY_CLASS_ERROR object_usage.cpp -o object_usage
//
// Expected output:
//   --- 1. global object ---
//   Person is singing!!!
//   --- 2. stack object, call with . ---
//   Person is singing!!!
//   Person is running!!!
//   --- 3. heap object, call with -> ---
//   Person is singing!!!
//   Person is running!!!
//   --- 4. p->f() is the same as (*p).f() ---
//   Person is singing!!!
#include <iostream>
using namespace std;

// #define SHOW_CALL_BY_CLASS_ERROR

class Person {
public:
    void sing() { cout << "Person is singing!!!" << endl; }
    void run() { cout << "Person is running!!!" << endl; }
};

Person g_p;     // global object: exists for the whole run of the program

int main()
{
    cout << "--- 1. global object ---" << endl;
    g_p.sing();

    cout << "--- 2. stack object, call with . ---" << endl;
    Person p1;
    p1.sing();
    p1.run();

    cout << "--- 3. heap object, call with -> ---" << endl;
    Person *p2 = new Person;
    p2->sing();
    p2->run();

    cout << "--- 4. p->f() is the same as (*p).f() ---" << endl;
    (*p2).sing();
    delete p2;      // a heap object must be released by hand

#ifdef SHOW_CALL_BY_CLASS_ERROR
    Person::sing(); // error: cannot call member function 'void Person::sing()' without object
#endif
    return 0;
}
