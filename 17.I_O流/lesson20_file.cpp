// lesson20_file.cpp：对照课件 17 第 4—6 页文件 IO 流。
// 文本：ofstream 写两行（一行字符串、一行数值），ifstream 用 getline 和 >> 读回；
// 二进制：Student 结构体整块 write 进文件，再 read 读回来打印校验。
// 课件第 5 页读回示例用 >> 去拆带空格的一行（"Hello C++ IO流"）是读不回来的：
// >> s 只拿到 Hello，>> d 撞上 "C++" 解析失败。稳妥写法是"一行文本用 getline、
// 数值行用 >>"，本程序就是这么存的。write/read 要的是地址和字节数，所以转 char*。
// 运行会在当前目录生成 lesson20_data.txt 和 lesson20_data.bin（内容固定，再次
// 运行因默认 ios::trunc 而覆盖），课后可直接删除。
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

struct Student {
    char name[20];
    int age;
};

int main() {
    const char* textFile = "lesson20_data.txt";
    const char* binFile = "lesson20_data.bin";

    // 1. 文本写：默认 ios::out | ios::trunc（再次运行覆盖旧文件）
    {
        std::ofstream fout(textFile);
        if (!fout.is_open()) {          // 打开必须判断，文件可能开不成功
            std::cerr << "cannot open " << textFile << '\n';
            return 1;
        }
        fout << "Hello C++ IO stream" << '\n';
        fout << 3.14 << ' ' << 100 << '\n';
        fout.close();                   // 手动关闭：提前把缓冲区刷进磁盘
    }

    // 2. 文本读：getline 读整行（含空格），>> 读数值
    {
        std::ifstream fin(textFile);
        if (!fin) {                     // 流对象本身就能当条件用
            std::cerr << "cannot open " << textFile << '\n';
            return 1;
        }
        std::string line;
        std::getline(fin, line);
        std::cout << "text line 1: " << line << '\n';
        double d = 0.0;
        int n = 0;
        fin >> d >> n;
        std::cout << "text line 2: " << d << ' ' << n << '\n';
        fin.close();
    }

    // 3. 二进制写：整结构体一次 write，字节数就是 sizeof(Student)
    {
        Student s{};
        std::strncpy(s.name, "LiHua", sizeof(s.name) - 1);   // 字面量 6 字节，装得下
        s.age = 20;
        std::ofstream fout(binFile, std::ios::out | std::ios::binary);
        if (!fout.is_open()) {
            std::cerr << "cannot open " << binFile << '\n';
            return 1;
        }
        fout.write(reinterpret_cast<char*>(&s), sizeof(Student));
        std::cout << "binary write: " << sizeof(Student) << " bytes\n";
        fout.close();
    }

    // 4. 二进制读：read 读回同样字节数，打印校验内容一致
    {
        Student res{};
        std::ifstream fin(binFile, std::ios::in | std::ios::binary);
        if (!fin) {
            std::cerr << "cannot open " << binFile << '\n';
            return 1;
        }
        fin.read(reinterpret_cast<char*>(&res), sizeof(Student));
        std::cout << "binary read : name=" << res.name << " age=" << res.age << '\n';
        fin.close();
    }

    std::cout << "done\n";
    return 0;
}
