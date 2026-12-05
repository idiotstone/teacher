#include <iostream>
#include <new>

int main() {
    int* normal = new int(10);
    int* checked = new (std::nothrow) int();
    const int* immutable = new const int(10);
    int n = 0;
    int* in_existing_storage = new (&n) int(50);
    std::cout << *normal << ' ' << (checked ? *checked : -1) << ' '
              << *immutable << ' ' << n << ' '
              << std::boolalpha << (in_existing_storage == &n) << '\n';
    delete normal;
    delete checked;    // checked 若为空，delete nullptr 也安全
    delete immutable;
    // in_existing_storage 指向 n 的现有存储；不能 delete
}
