// lesson30_capstone.cpp：第 30 课时综合上机的参考实现（文件在 24.智能指针/ 目录，
// 第 30 课时备案从仓库根目录跨目录引用）。
// 把课程主线串在一个小程序里：继承与虚函数（12—15 课时）、运算符重载不涉及、
// 模板与 STL（21—23 课时）、函数对象与 lambda（26 课时）、泛型算法（28 课时）、
// 智能指针（29 课时）。
//   - vector<unique_ptr<Employee>> 存多态对象：智能指针管内存，容器管集合；
//   - 虚函数 monthlyPay/title 完成多态报表；
//   - map<string,int> 按部门统计人数，map<string,double> 累计部门工资；
//   - sort + lambda 按实发工资排序（unique_ptr 可移动，sort 挪得动）；
//   - accumulate + lambda 求工资总额（初始值 0.0，呼应第 28 课时）；
//   - 全程零 delete：main 结束时析构自动打印，验证自动释放。
#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>   // accumulate 在 <numeric>，不在 <algorithm>（第 28 课时的坑）
#include <string>
#include <vector>

class Employee {
public:
    Employee(const std::string& name, const std::string& dept, double salary)
        : name_(name), dept_(dept), salary_(salary) {}
    virtual ~Employee() { std::cout << "  ~Employee(" << name_ << ")\n"; }  // 虚析构：多态删除的前提
    virtual double monthlyPay() const = 0;   // 纯虚函数：抽象类（第 17 课时）
    virtual std::string title() const = 0;
    const std::string& name() const { return name_; }
    const std::string& dept() const { return dept_; }
protected:
    double salary() const { return salary_; }  // 派生类可读，外界走 monthlyPay
private:
    std::string name_;
    std::string dept_;
    double salary_;
};

class Manager : public Employee {             // 经理：固定津贴 4000
public:
    Manager(const std::string& n, const std::string& d, double s)
        : Employee(n, d, s) {}
    double monthlyPay() const override { return salary() + 4000; }
    std::string title() const override { return "Manager"; }
};

class Engineer : public Employee {            // 工程师：拿全额
public:
    Engineer(const std::string& n, const std::string& d, double s)
        : Employee(n, d, s) {}
    double monthlyPay() const override { return salary(); }
    std::string title() const override { return "Engineer"; }
};

class Intern : public Employee {              // 实习生：发一半
public:
    Intern(const std::string& n, const std::string& d, double s)
        : Employee(n, d, s) {}
    double monthlyPay() const override { return salary() / 2; }
    std::string title() const override { return "Intern"; }
};

void report(const std::unique_ptr<Employee>& e) {   // for_each 的回调（第 28 课时）
    std::cout << "  " << e->title() << ' ' << e->name()
              << " (" << e->dept() << ") pay = " << e->monthlyPay() << '\n';
}

int main() {
    std::vector<std::unique_ptr<Employee>> staff;   // 容器 + 智能指针：只管存，不管释放
    staff.push_back(std::make_unique<Manager>("Alice", "R&D", 20000));
    staff.push_back(std::make_unique<Engineer>("Bob", "R&D", 12000));
    staff.push_back(std::make_unique<Engineer>("Carol", "QA", 10000));
    staff.push_back(std::make_unique<Intern>("Dave", "QA", 4000));
    staff.push_back(std::make_unique<Manager>("Eve", "HR", 15000));

    std::cout << "-- 1. staff list (virtual monthlyPay) --\n";
    std::for_each(staff.begin(), staff.end(), report);

    std::cout << "-- 2. headcount & payroll by dept (map) --\n";
    std::map<std::string, int> headcount;           // 有序：按部门名排序输出
    std::map<std::string, double> payroll;
    for (const auto& e : staff) {
        headcount[e->dept()] += 1;                  // 每个键第一次出现时自动插入 0
        payroll[e->dept()] += e->monthlyPay();
    }
    for (const auto& kv : headcount)
        std::cout << "  " << kv.first << " : " << kv.second << " people, "
                  << payroll[kv.first] << " total\n";

    std::cout << "-- 3. staff sorted by pay (sort + lambda) --\n";
    std::sort(staff.begin(), staff.end(),
              [](const std::unique_ptr<Employee>& a, const std::unique_ptr<Employee>& b) {
                  return a->monthlyPay() < b->monthlyPay();   // 升序：工资低的在前
              });
    std::for_each(staff.begin(), staff.end(), report);

    std::cout << "-- 4. total payroll (accumulate) --\n";
    double total = std::accumulate(
        staff.begin(), staff.end(), 0.0,
        [](double sum, const std::unique_ptr<Employee>& e) { return sum + e->monthlyPay(); });
    std::cout << "  total = " << total << '\n';

    std::cout << "-- end of main: no delete written anywhere --\n";
    return 0;                                       // staff 析构 -> 逐个释放，看下面
}
