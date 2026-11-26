# 第 12 节课示例 —— 继承和多态1（配套可运行演示）

> 对应课件：`12 - C++第12节课 - 继承和多态1.pdf`
> 覆盖知识点：**认识继承（组合 vs 继承）/ 继承方式与访问限定 / 派生类对象的构造和析构**
> 说明：课件标题含"多态1"，但本节 PDF 正文只讲继承；多态将在后续课程展开，本示例末尾已埋伏笔。

---

## 一、编译环境（已装好）

| 组件 | 版本 | 用途 |
|---|---|---|
| WinLibs MinGW-w64 (GCC) | 16.2.0 | 主力编译器：g++（本节全是 C++，不用 gcc） |
| VS Code + C/C++ 插件 | — | 已配好 IntelliSense 和一键编译任务（见 `..\..\.vscode\`） |

**安装方式**（重装电脑后一条命令恢复）：

```powershell
winget install --id BrechtSanders.WinLibs.POSIX.UCRT -e
```

- 安装路径已自动加入**用户 PATH**：新开的 cmd / PowerShell 里 `g++` 直接可用。
- ⚠️ 本节全部是 C++ 代码，只用 `g++`，不涉及 PATH 里那个老的 TelinkSDK `gcc` 的坑。
- 但 `three_ways.cpp` 用到 `static_assert` + `std::is_convertible`，脚本里已显式加 `-std=c++17`。

## 二、快速开始

**上课看 [课堂演示手册.md](课堂演示手册.md)** —— 三个知识点的逐分钟演示流程、全部命令与预期输出、话术板书、防翻车清单。

```
00_env\check_env.bat          ← 先跑这个：环境自检（1 分钟）
run_all.bat                   ← 一键演示全部 3 个知识点（约 20 秒跑完）
```

也可以按知识点单独运行（上课讲到哪跑到哪）：

| 脚本 | 演示内容 | 对应课件 |
|---|---|---|
| `01_composition_inherit\show_01.bat` | 组合 vs 继承：两个对象关系各跑一遍 | 1.1–1.3 |
| `02_access_control\show_02.bat` | 访问限定 + 内存布局 + 三种继承方式 + 2 个报错 | 2.1–2.2 |
| `03_ctor_dtor\show_03.bat` | 构造/析构顺序 + 2 个报错 | 3.1–3.2 |

每个知识点目录里还有 `error_*.cpp` 文件——**故意写错、预期编译报错**的示例，
文件头注释里写明了预期错误信息，上课现场编译给学生看报错原文。

## 三、每个演示预期看到什么（验收标准）

### 1. 组合 vs 继承（01_composition_inherit）

- `composition.cpp`：`张三，出生日期：2005-3-15`（Birthday 对象是 Person 的**成员变量**）
- `inheritance.cpp`：`姓名：李四，年龄：20，学号：898967755`（Student **复用** Person 的成员函数）

### 2. 继承方式与访问限定（02_access_control）

- `public_inherit.cpp` 运行：
  ```
  外部访问 b.ma = 11
  派生类内访问 ma = 11
  派生类内访问 mb = 22
  sizeof(A) = 12
  sizeof(B) = 16
  ```
- `memory_layout.cpp` 运行（**内存布局实证**）：
  ```
  B 对象共 16 字节，各成员相对首地址的偏移：
    A::ma 偏移 0 字节
    A::mb 偏移 4 字节
    A::mc 偏移 8 字节   <- private 照样占内存
    B::md 偏移 12 字节   <- 自己的成员排在最后
  ```
- `three_ways.cpp` 运行：三条 `static_assert` 通过 → **只有 public 继承对外保持 is-a 关系**；
  三种继承在派生类内部都能访问 `ma`。
- 两个报错示例：
  - `error_base_private.cpp` → `'int A::mc' is private within this context`
  - `error_outer_access.cpp` → `'int A::mb' is protected within this context`

### 3. 派生类对象的构造和析构（03_ctor_dtor）

- `ctor_dtor.cpp` 运行（**顺序实证**）：
  ```
  --- 创建 Student 对象 ---
  ① Person(string, int, string)  构造
  ② Student(string, int, string, string)  构造
  --- main 结束，对象离开作用域，开始析构 ---
  ③ ~Student()  析构
  ④ ~Person()  析构
  ```
- 两个报错示例：
  - `error_init_base_member.cpp` → `class 'Student' does not have any field named '_name'`
  - `error_no_default_ctor.cpp` → `no matching function for call to 'Person::Person()'`

## 四、命令速查（新终端手动演示用）

```powershell
# 编译并运行
g++ xxx.cpp -o xxx.exe          # C++
.\xxx.exe

# 故意编译报错的示例（报错原文就是教学内容）
g++ -c error_xxx.cpp            # 只编译，报错即预期结果

# 编译期断言演示（C++17）
g++ -std=c++17 three_ways.cpp -o three_ways.exe
```

VS Code 里（上课改代码最方便）：打开 .cpp 文件后按 `Ctrl+Shift+B`
选择任务：**C++: 编译并运行 / 编译看汇编 / 查看目标文件符号**（配置见 `..\..\.vscode\tasks.json`）。

## 五、目录结构

```
第12节课示例/
├── README.md                       本文件
├── 课堂演示手册.md                  逐分钟演示流程（上课用这本）
├── run_all.bat                     一键演示全部
├── 00_env/check_env.bat            环境自检
├── 01_composition_inherit/         组合 vs 继承（课件 1.1–1.3）
│   ├── composition.cpp             组合：生日是人类的一部分
│   ├── inheritance.cpp             继承：学生是人类的一种
│   └── show_01.bat
├── 02_access_control/              继承方式与访问限定（课件 2.1–2.2）
│   ├── public_inherit.cpp          公有继承 + 访问限定 + sizeof
│   ├── memory_layout.cpp           内存布局：偏移实测
│   ├── three_ways.cpp              三种继承方式 static_assert 验证
│   ├── error_base_private.cpp      报错：派生类访问基类 private
│   ├── error_outer_access.cpp      报错：外部访问 protected
│   └── show_02.bat
└── 03_ctor_dtor/                   构造与析构（课件 3.1–3.2）
    ├── ctor_dtor.cpp               正确示例：顺序实证
    ├── error_init_base_member.cpp  报错：派生类初始化基类成员
    ├── error_no_default_ctor.cpp   报错：未显式调用基类构造
    └── show_03.bat
```

## 六、与第 1 节课示例的衔接

- 沿用同一套工具链、同一个 `.vscode` 任务配置、同一套"源码 UTF-8 + bat GBK/CRLF"约定。
- 沿用"**故意写错、用编译器报错原文教学**"的设计（`error_*.cpp` 不参与正常构建）。
- 第 1 节课用 `nm` 看符号**自证**重载原理；本节改用 `static_assert` 编译期断言**自证**继承规则——
  思路一致：**让编译器自己开口说话**，比老师口头解释更有说服力。
- 承接第 1 节课结尾伏笔（`const int &a = 20;` 引用），本节进入类与类的关系，是 OOP 的第一课。

## 七、已知的编码小知识（本机中文 Windows）

- `.bat` 脚本是 **GBK 编码 + CRLF**（中文 Windows cmd 的标准姿势，直接双击即可）。
- 源码 `.cpp` 是 **UTF-8**（VS Code 默认，中文注释正常）。
- 与第一课不同：本节程序输出含中文（人名、中文标签），因此 `show_*.bat` 在**每处运行 exe 前后**
  临时 `chcp 65001` / `chcp 936`——中文提示行始终在 GBK 代码页下输出，程序输出在 UTF-8 下输出，
  两边都不乱码。手动敲命令演示时，若程序输出中文乱码，先在终端敲 `chcp 65001`。
- 编译器报错里引用源码行时中文注释可能显示乱码（两种编码不一致所致），
  不影响演示——报错信息本身是英文。
- 上课请在 **cmd 或双击**运行 `show_*.bat`，不要在 Git Bash 终端里跑（GBK 会乱码）。
