#include <iostream>

class Trace {
public:
    explicit Trace(int id) : id_(id) {
        std::cout << "Constructed " << id_ << '\n';
    }
    ~Trace() {
        std::cout << "Destroyed " << id_ << '\n';
    }
    void show() const {
        std::cout << "this->id = " << this->id_ << '\n';
    }
private:
    int id_;
};

int main() {
    Trace a(1);
    Trace b(2);
    a.show();
    b.show();
    {
        Trace c(3);
        c.show();
    }
    Trace* d = new Trace(4);
    delete d;
    std::cout << "Reached end of main\n";
}
