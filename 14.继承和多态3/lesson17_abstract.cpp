// lesson17_abstract.cpp：对照课件 14 第 4 页纯虚函数和抽象类。
// Shape 的 area 没法在基类里实现（还不知道具体是什么形状），声明成纯虚函数；
// 拥有纯虚函数的类是抽象类：不能实例化对象，但可以定义指针和引用——
// 指针和引用正是多态调用的入口。派生类必须重写全部纯虚函数才能实例化。
// 注释掉的行是诊断题：取消注释后用 g++ -fsyntax-only 只编译观察诊断，不运行。
#include <iostream>
#include <string>

class Shape {
public:
    explicit Shape(std::string name) : name_(std::move(name)) {}
    virtual double area() const = 0;   // 纯虚函数：只给接口，不给实现
    virtual ~Shape() = default;
    void describe() const {            // 普通成员函数可以调用纯虚接口
        std::cout << name_ << " area = " << area() << '\n';
    }
protected:
    std::string name_;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : Shape("Circle"), radius_(radius) {}
    double area() const { return 3.14159 * radius_ * radius_; }
private:
    double radius_;
};

class Rect : public Shape {
public:
    Rect(double w, double h) : Shape("Rect"), w_(w), h_(h) {}
    double area() const { return w_ * h_; }
private:
    double w_;
    double h_;
};

// class Blob : public Shape {};       // 没有重写 area：Blob 仍是抽象类
// Blob b;                             // 诊断题：不能实例化抽象类的派生类

int main() {
    Circle circle(2.0);
    Rect rect(3.0, 4.0);
    // Shape s("Shape");              // 诊断题：抽象类不能实例化对象
    Shape* shapes[] = { &circle, &rect };   // 抽象类可以定义指针
    double total = 0.0;
    for (const Shape* s : shapes) {
        s->describe();                      // 多态调用：指向谁就调谁的 area
        total += s->area();
    }
    std::cout << "total area = " << total << '\n';
    Shape& ref = circle;                    // 抽象类可以定义引用
    ref.describe();
    return 0;
}
