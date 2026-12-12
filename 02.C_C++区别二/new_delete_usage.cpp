// Usage examples of new and delete.
//
// Compile and run:
//   g++ new_delete_usage.cpp -o new_delete_usage
//   ./new_delete_usage
//
// Expected output:
//   --- 1. single variable ---
//   *a = 5
//   *b = 10
//   --- 2. array ---
//   sum = 30
//   --- 3. object with constructor arguments ---
//   Point(3, 4)
//   Point at (3, 4)
//   ~Point(3, 4)
//   --- 4. object array ---
//   Point() (0, 0)
//   Point() (0, 0)
//   ~Point(0, 0)
//   ~Point(0, 0)
//   --- 5. nothrow ---
//   allocation ok
#include <cstdio>
#include <new>

class Point {
public:
    Point() : x(0), y(0) { std::printf("Point() (0, 0)\n"); }
    Point(int px, int py) : x(px), y(py) { std::printf("Point(%d, %d)\n", x, y); }
    ~Point() { std::printf("~Point(%d, %d)\n", x, y); }
    void print() const { std::printf("Point at (%d, %d)\n", x, y); }

private:
    int x;
    int y;
};

int main()
{
    // 1. single variable: new T / new T(value), released with delete
    std::printf("--- 1. single variable ---\n");
    int *a = new int;          // uninitialized, assign before use
    *a = 5;
    int *b = new int(10);      // initialized to 10
    std::printf("*a = %d\n", *a);
    std::printf("*b = %d\n", *b);
    delete a;
    delete b;
    a = nullptr;               // avoid a dangling pointer
    b = nullptr;

    // 2. array: new T[n], released with delete[]
    std::printf("--- 2. array ---\n");
    int *arr = new int[5];
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        arr[i] = i * i;
        sum += arr[i];
    }
    std::printf("sum = %d\n", sum);
    delete[] arr;              // new[] must be paired with delete[]
    arr = nullptr;

    // 3. object: new passes arguments to the constructor, delete calls the destructor
    std::printf("--- 3. object with constructor arguments ---\n");
    Point *p = new Point(3, 4);
    p->print();
    delete p;
    p = nullptr;

    // 4. object array: the default constructor runs for every element
    std::printf("--- 4. object array ---\n");
    Point *ps = new Point[2];
    delete[] ps;               // the destructor runs for every element
    ps = nullptr;

    // 5. nothrow: returns nullptr on failure instead of throwing std::bad_alloc
    std::printf("--- 5. nothrow ---\n");
    int *buf = new (std::nothrow) int[4];
    if (buf == nullptr) {
        std::printf("allocation failed\n");
    } else {
        std::printf("allocation ok\n");
        delete[] buf;
    }

    return 0;
}
