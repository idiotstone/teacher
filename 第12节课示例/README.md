# 第 12 节课示例：继承主线 + 多态彩蛋

> 配套课件：[12 - C++第12节课 - 继承和多态1.pdf](../12%20-%20C++第12节课%20-%20继承和多态1.pdf)  
> 核心内容：组合与继承、继承方式与访问限定、派生类构造和析构。  
> 选讲彩蛋：用 5 分钟的“动物园程序员面试”建立运行时多态的第一印象。

## 一、这套示例是否适合试讲

总体合理，知识顺序是“先选关系，再看权限，最后看对象生命周期”，与 PDF 正文一致。建议按下面的边界来讲：

1. **前三部分是本课必讲主线，约 35 分钟。**
2. **PDF 正文实际上还没有正式展开多态。** 第四部分只作 5 分钟彩蛋，不在本节深挖虚表、动态绑定实现和纯虚函数。
3. `sizeof` 和成员偏移只表示**当前编译器的实测布局**，不能讲成所有平台都必须如此。
4. `public` 继承不仅是语法上的可转换，更表达“派生类对象可以当作基类对象使用”的 is-a 关系。

推荐记忆句：

- **选关系：有一个，用组合；是一种，用继承。**
- **看权限：公有原样，保护全保，私有全私；基类私有，派生类别惦记。**
- **看顺序：进场先长辈，退场先晚辈。**
- **看多态：继承让对象成为一家人，虚函数让对象说自己的话。**

## 二、明天上课前只做两步

### 方法 A：双击（最省心）

1. 双击 `00_setup_and_check.cmd`：优先复用 PATH 或 `C:\msys64` 中已有的 `g++`；若确实没有编译器，才通过 winget 安装 WinLibs MinGW-w64。随后加入用户 PATH，并编译运行一个最小 C++17 程序。
2. 双击 `01_run_class_demo.cmd`：编译并运行全部正常示例，同时确认 4 个故意写错的示例确实被编译器拦截。

### 方法 B：在 PowerShell 中执行

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\00_env\setup_env.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File .\run_all.ps1
```

若想在总验证中展开显示 4 段预期报错的完整诊断：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\run_all.ps1 -ShowCompilerErrors
```

`setup_env.ps1` 不依赖用户名、盘符或固定 GCC 版本：它依次检查 PATH、常见 MSYS2 目录和 winget 的动态安装目录，全部未找到时才执行安装。

## 三、课堂流程

| 顺序 | 内容 | 建议时长 | 入口 |
|---|---|---:|---|
| 1 | 组合 vs 继承：先判断 a-part-of / a-kind-of | 8 分钟 | `01_composition_inherit` |
| 2 | 三种继承方式、访问限定、对象布局观察 | 15 分钟 | `02_access_control` |
| 3 | 基类/派生类构造析构顺序 | 12 分钟 | `03_ctor_dtor` |
| 4 | 动物园程序员面试：运行时多态预告 | 5 分钟，可选 | `04_polymorphism_teaser` |
| 收尾 | 三道小测 + 一句话复盘 | 3–5 分钟 | [课堂演示手册.md](课堂演示手册.md) |

时间不够时，先删第四部分和彩蛋，前三部分的主线不受影响。

## 四、验收时应看到什么

### 1. 组合 vs 继承

- `composition.cpp`：`张三，出生日期：2005-3-15`
- `inheritance.cpp`：`姓名：李四，年龄：20，学号：898967755`

### 2. 访问控制

- `public_inherit.cpp`：派生类内部能访问 `public/protected`，外部只能访问保持为 `public` 的成员。
- `memory_layout.cpp`：第一行明确提示“本机实测”；常见 GCC 实现通常显示 A 的三个 `int` 加 B 的一个 `int`，但数值不是跨编译器承诺。
- `three_ways.cpp`：三条 `static_assert` 通过，说明只有 `public` 继承对外保持可转换的 is-a 关系。
- 两个 `error_*.cpp`：分别出现 `is private within this context` 和 `is protected within this context`。

### 3. 构造和析构

```text
--- 创建 Student 对象 ---
① Person(string, int, string)  构造
② Student(string, int, string, string)  构造
--- main 结束，对象离开作用域，开始析构 ---
③ ~Student()  析构
④ ~Person()  析构
```

另外两个错误示例应分别包含 `does not have any field named` 和 `no matching function for call`。

### 4. 多态彩蛋

同一个 `interview(const Animal&)` 依次接收猫、狗、鸭，实际调用各自 `override` 的 `speak()`：

```text
猫选手：喵！我有九条命，改需求请先排队。
狗选手：汪！protected 骨头，外人不许碰。
鸭选手：嘎！这不是 Bug，这是未写进文档的特性。
```

课堂只追问一句：**“主持函数明明只认识 Animal，为什么三位选手说出了不同台词？”** 然后用“`virtual` + 实际对象类型”揭晓即可。

## 五、单独手动演示的命令

```powershell
# 正常示例
& g++ -std=c++17 -Wall -Wextra -pedantic .\xxx.cpp -o .\xxx.exe
.\xxx.exe

# 故意报错的示例：报错本身就是教学内容
& g++ -std=c++17 -Wall -Wextra -pedantic -c .\error_xxx.cpp
```

所有正常示例统一使用 C++17 和警告参数，避免课堂上每个文件记一套命令。

## 六、目录结构

```text
第12节课示例/
├── 00_setup_and_check.cmd              双击安装并验证环境
├── 01_run_class_demo.cmd               双击编译运行全套示例
├── run_all.ps1                         可移植的一键验证入口
├── README.md
├── 课堂演示手册.md
├── 00_env/
│   └── setup_env.ps1                   查找/安装 g++、更新 PATH、冒烟测试
├── 01_composition_inherit/
│   ├── composition.cpp
│   └── inheritance.cpp
├── 02_access_control/
│   ├── public_inherit.cpp
│   ├── memory_layout.cpp
│   ├── three_ways.cpp
│   └── error_*.cpp
├── 03_ctor_dtor/
│   ├── ctor_dtor.cpp
│   └── error_*.cpp
└── 04_polymorphism_teaser/
    └── polymorphism_teaser.cpp
```

旧版 `.bat` 仍保留用于原来的分段课堂流程；新机器和新终端以 `.cmd + PowerShell` 入口为准，因为它不写死用户名、盘符或 winget 版本目录。

## 七、课件中需要提前知道的两个笔误

1. 课件访问示例中的 `end` 应为 `endl`。
2. 课件构造函数正确版写成了 `Person(name, age, id)`，第三个参数语义上应为 `sex`；示例代码已修正为 `Person(name, age, sex)`。

完整逐分钟话术、互动题和防翻车提示见 [课堂演示手册.md](课堂演示手册.md)。
