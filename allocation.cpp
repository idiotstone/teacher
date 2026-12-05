#include <iostream>
#include <new>

int main() {
    try {
        int* uninitialized = new int;       // 不读取 *uninitialized
        int* value = new int(20);
        int* raw_array = new int[3];        // 不读取原有元素
        int* zero_array = new int[3]();
        int* listed_array = new int[6]{1, 2, 3, 4, 5};
        std::cout << *value << ' ' << zero_array[2] << ' '
                  << listed_array[0] << ' ' << listed_array[5] << '\n';
        delete uninitialized;
        delete value;
        delete[] raw_array;
        delete[] zero_array;
        delete[] listed_array;
    } catch (const std::bad_alloc&) {
        std::cout << "allocation failed\n";
    }
}
