#include <iostream>
#include <string>

namespace MyNameSpace {
    int g_data = 10;
    int sum(int a, int b) { return a + b; }
}

int main() {
    std::cout << MyNameSpace::g_data << ' '
              << MyNameSpace::sum(10, 20) << '\n';
    {
        using std::cout;
        using std::string;
        string word = "hello";
        cout << word << '\n';
    }
    {
        using namespace std;
        string word = "world";
        cout << word << '\n';
    }
}
