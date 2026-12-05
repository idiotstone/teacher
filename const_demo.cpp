#include <iostream>
#include <vector>

int main() {
    const int fixed = 3;
    int values[fixed] = {1, 2, 3};
    int mutable_value = 10;
    const int* read_only_view = &mutable_value;
    mutable_value = 20;
    std::vector<int> dynamic_values(static_cast<std::size_t>(mutable_value), 0);
    std::cout << values[0] + values[1] + values[2] << ' '
              << *read_only_view << ' ' << dynamic_values.size() << '\n';
}
