// Size of an object: only member variables count; member functions are shared by all objects.
//
// Compile and run:
//   g++ object_size.cpp -o object_size
//   ./object_size
//
// Expected output (common x86 / x64 compilers):
//   --- 1. Person: char[50] + int + char ---
//   sizeof(Person) = 60
//   --- 2. member functions take no space in an object ---
//   sizeof(OnlyMethods) = 1
//   sizeof(Empty) = 1
//   --- 3. member order changes the padding ---
//   sizeof(Padded) = 12
//   sizeof(Packed) = 8
#include <iostream>
using namespace std;

#define NAME_LEN 50

class Person {
public:
    // Member functions live in the code segment (.text), one copy for the whole class.
    void sing() { cout << "Person is singing!!!" << endl; }
    void dance() { cout << "Person is dancing!!!" << endl; }
    void jump() { cout << "Person is jumping!!!" << endl; }
    void run() { cout << "Person is running!!!" << endl; }

private:
    // Layout (int needs 4-byte alignment on common x86 / x64 compilers):
    //   offset  0 ~ 49  mName, 50 bytes
    //   offset 50 ~ 51  2 bytes of padding, so that mAge starts at 52 (a multiple of 4)
    //   offset 52 ~ 55  mAge, 4 bytes
    //   offset 56       mSex, 1 byte
    //   offset 57 ~ 59  3 bytes of padding: the object size must be a multiple of the
    //                   largest alignment (4), so 57 is rounded up to 60
    // The data is 50 + 4 + 1 = 55 bytes, the other 5 bytes are padding.
    char mName[NAME_LEN];
    int mAge;
    char mSex;
};

// No member at all, but the size is 1, not 0: every object must have its own unique
// address, otherwise &a == &b for two different objects. The byte is only a placeholder.
class Empty {
};

// Only member functions. They live in the code segment, not in the object, so the object
// holds no data and gets the same 1 placeholder byte as Empty.
class OnlyMethods {
public:
    void f() {}
    void g() {}
};

struct Padded {
    char a;     // 1 byte + 3 bytes padding
    int b;      // 4 bytes
    char c;     // 1 byte + 3 bytes padding at the end
};

struct Packed {
    int b;      // 4 bytes
    char a;     // 1 byte
    char c;     // 1 byte + 2 bytes padding at the end
};

int main()
{
    cout << "--- 1. Person: char[50] + int + char ---" << endl;
    cout << "sizeof(Person) = " << sizeof(Person) << endl;

    cout << "--- 2. member functions take no space in an object ---" << endl;
    cout << "sizeof(OnlyMethods) = " << sizeof(OnlyMethods) << endl;
    cout << "sizeof(Empty) = " << sizeof(Empty) << endl;

    cout << "--- 3. member order changes the padding ---" << endl;
    cout << "sizeof(Padded) = " << sizeof(Padded) << endl;
    cout << "sizeof(Packed) = " << sizeof(Packed) << endl;

    return 0;
}
