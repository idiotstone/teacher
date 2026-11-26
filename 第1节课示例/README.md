# 第 1 节课示例 —— C/C++ 区别一（配套可运行演示）

> 对应课件：`01 - C++第1节课 - C_C++区别一.pdf`
> 覆盖知识点：**默认参数 / inline 内联 / 函数重载与函数符号 / const**

---

## 一、编译环境（已装好）

| 组件 | 版本 | 用途 |
|---|---|---|
| WinLibs MinGW-w64 (GCC) | 16.2.0 | 主力编译器：gcc / g++ / nm / objdump / c++filt |
| LLVM clang++ | 20.1.0 | 加映：按 MSVC ABI 编译，展示 MSVC 风格符号 |
| VS Code + C/C++ 插件 | — | 已配好 IntelliSense 和一键编译任务（见 `..\..\.vscode\`） |

**安装方式**（重装电脑后一条命令恢复）：

```powershell
winget install --id BrechtSanders.WinLibs.POSIX.UCRT -e
```

- 安装路径已自动加入**用户 PATH**：新开的 cmd / PowerShell 里 `g++`、`nm`、`objdump`、`c++filt` 直接可用。
- ⚠️ 注意：本机系统 PATH 里有一个老的 `C:\TelinkSDK\bin\gcc.exe`（4.5.2，优先级更高），
  所以**新终端里裸敲 `gcc` 是老编译器**。课程编译 C 文件请用：
  - `x86_64-w64-mingw32-gcc`（同一个新 GCC 的别名），或者
  - 直接用本目录各 `show_*.bat`（脚本内部已把新工具链排到 PATH 最前，不受影响）。

## 二、快速开始

**上课看 [课堂演示手册.md](课堂演示手册.md)** —— 四个知识点的逐分钟演示流程、全部命令与预期输出、话术板书、防翻车清单。

```
00_env\check_env.bat          ← 先跑这个：环境自检（1 分钟）
run_all.bat                   ← 一键演示全部 4 个知识点（约 30 秒跑完）
```

也可以按知识点单独运行（上课讲到哪跑到哪）：

| 脚本 | 演示内容 | 对应课件 |
|---|---|---|
| `01_default_args\show_asm.bat` | sum(10) 与 sum(10,20) 的汇编一模一样（mov edx,0x14） | 1.4 |
| `02_inline\show_inline.bat` | debug(-O0) 有 call / release(-O2) 无 call / 递归不展开 | 2.2–2.3 |
| `03_overload_symbols\show_symbols.bat` | C 符号 vs C++ 符号（重载原理，**本课灵魂**） | 3.1–3.2 |
| `03_overload_symbols\extern_c\show_extern_c.bat` | extern "C"：先复现链接错误，再修复 | 3.3 |
| `03_overload_symbols\compat_header\show_compat.bat` | __cplusplus 兼容头文件：一个 .h 两边通用 | 3.4 |
| `04_const\show_const.bat` | C 打印 20 20 / C++ 打印 10 20 等全部对比 | 第 4 节 |

每个知识点目录里还有 `error_*.c/.cpp` 文件——**故意写错、预期编译报错**的示例，
文件头注释里写明了预期错误信息，上课现场编译给学生看报错原文。

## 三、用 CMake 构建（01_default_args 已配好）

`01_default_args/` 下有 [CMakeLists.txt](01_default_args/CMakeLists.txt) + [CMakePresets.json](01_default_args/CMakePresets.json)，
preset 已锁定 WinLibs GCC 16（C 用 `x86_64-w64-mingw32-gcc`，避开 PATH 里 TelinkSDK 老 gcc 的坑）。
在 VS Code 终端（重启 VS Code 后）或新开的 cmd 里：

```powershell
cd 第1节课示例\01_default_args
cmake --workflow --preset all    # 一键：配置 + 构建（最省心，重装/换目录后用它）
cmake --build --preset mingw     # 日常构建（build 目录已存在时用这个，更快）
.\build\default_args.exe
```

> `cmake --build` 报 "build is not a directory" = 还没配置过，
> 先跑一次 `cmake --workflow --preset all` 即可。

可选目标（上课演示用）：

```powershell
cmake --build build --target run_default_args   # 构建并运行，直接看输出
cmake --build build --target asm_show           # 反汇编 main：验证两处 mov edx,0x14 一模一样
cmake --build build --target error_01           # [a] 默认参数写进 .c   -> 展示编译报错
cmake --build build --target error_02           # [b] 默认值从左往右给  -> 展示编译报错
cmake --build build --target error_03           # [c] 默认值写了两次    -> 展示编译报错
```

设计说明：
- `error_*.c/.cpp` 是故意写错的示例，**不参与默认构建**（否则 `cmake --build` 直接失败）；
  单独 `--target error_xx` 时才去编译它们，报错原文照常打印，但目标显示成功——
  因为"编译失败"正是这个示例要演示的正确结果。
- 默认构建不带优化（等效 -O0），`asm_show` 看到的才是原始传参指令。
- 装了 VS Code CMake Tools 插件的话，preset `mingw` 会自动出现在底部状态栏，点选即可。

## 四、每个演示预期看到什么（验收标准）

### 1. 默认参数（01_default_args）

- `default_args.cpp` 运行：`sum(30,40)=70`、`sum(50)=70`、`sum()=30`
- 三个 error 文件的报错：
  - `.c` 里写默认参数 → `error: expected ... before '=' token`（C 没这个语法）
  - `int sum(int a = 10, int b)` → `default argument missing for parameter 2`（只能从右往左）
  - 默认值写两次 → `redefinition of default argument`（全工程只能一次）
- `show_asm.bat` 反汇编：**`sum(10,20)` 和 `sum(10)` 的传参指令完全相同**
  （都是 `mov edx,0x14`，0x14=20，默认值是编译器填的，不是运行时偷懒）

### 2. inline（02_inline）

- `-O0`（debug）：反汇编能搜到 `_Z3sumii`，`call` 还在 → inline 没生效
- `-O2`（release）：搜不到 `_Z3sumii`，函数体直接展开成加法 → inline 生效
- 双递归 `fib`：即便 `-O2`，`call fib` 依然在 → 递归无法展开
- 彩蛋：简单自递归 `factorial` 会被新 GCC 改写成循环（连符号都消失），
  演示"递归不能内联"要用双递归 fib 才稳（源文件注释里有说明，可当进阶话题）

### 3. 函数重载与符号（03_overload_symbols）—— 本课灵魂

同一组 `compare` 函数，三种编译器的符号对比（`show_symbols.bat` 输出）：

| 编译器 | (int,int) 的符号 | 说明 |
|---|---|---|
| C (gcc) | `compare` | 只看函数名 → 4 个同名必冲突 → **C 不支持重载** |
| C++ (g++) | `_Z7compareii` | 名字+参数编进符号（GCC 修饰规则） |
| C++ (clang++, MSVC ABI) | `?compare@@YA_NHH@Z` | MSVC 修饰规则，风格不同但原理一样 |

课件上写的 `compare_int_int` 是"概念符号"；真实编译器用的是**名字修饰（name mangling）**。
还原方法：`nm -C 文件.o` 或 `c++filt _Z7compareii`。

- `overload.cpp` 运行：每次调用打印实际匹配到的重载版本（编译器按实参选）
- extern "C"：C 写的 `sumlib.dll` 符号是 `sum`；C++ 不加 extern "C" 链接报
  `undefined reference to 'sum(int, int)'`（它在找 `_Z3sumii`）；加上后链接成功输出 50
- 兼容头文件：`mylib.h` 用 `#ifdef __cplusplus` 保护 extern "C" 后，
  `use_c.c`（gcc）和 `use_cpp.cpp`（g++）链接**同一个** `mylib.o` 都成功

### 4. const（04_const）

- 同一段撬棍代码：**C 打印 `a=20, *p=20`；C++ 打印 `a=10, *p=20`**
  （C++ 在编译阶段把 a 替换成 10，那份被改的内存根本不看——连 -O0 都这样）
- 数组长度：C 里 `int array[a]` 报错（a 是常变量）；C++ 里合法（真常量）
  （注：GCC 在函数内会把它当"变长数组"容忍，所以 error 示例把数组放全局区，报错最干脆）
- 初始化：C 里 `const int a;` 编译通过（但没意义）；C++ 里直接报错

## 五、命令速查（新终端手动演示用）

```powershell
# 编译并运行
g++ xxx.cpp -o xxx.exe          # C++
x86_64-w64-mingw32-gcc xxx.c -o xxx.exe   # C（避开老的 Telink gcc）
.\xxx.exe

# 看符号（重载原理）
g++ -c xxx.cpp                  # 只编译不链接 -> xxx.o
nm xxx.o                        # 看修饰后的符号
nm -C xxx.o                     # 还原成可读形式
c++filt _Z7compareii            # 单个符号还原

# 看汇编（默认参数/inline）
g++ -O0 -c xxx.cpp -o xxx.o     # -O0=debug  -O2=release
objdump -d -Mintel xxx.o        # Intel 语法反汇编（和课件风格一致）
```

VS Code 里（上课改代码最方便）：打开 .c/.cpp 文件后按 `Ctrl+Shift+B`
选择任务：**编译并运行 / 编译看汇编 / 查看目标文件符号**。

## 六、目录结构

```
第1节课示例/
├── run_all.bat                     一键演示全部
├── 00_env/check_env.bat            环境自检
├── 01_default_args/                默认参数：用法 + 3个报错示例 + 汇编对比
│   ├── CMakeLists.txt + CMakePresets.json   ← CMake 构建（见上文第三节）
│   └── try_build_error.cmake        error_xx 目标的"展示报错"辅助脚本
├── 02_inline/                      inline：debug/release 对比 + 递归
├── 03_overload_symbols/            重载：符号对比（C/GCC-C++/MSVC 三种）
│   ├── extern_c/                   extern "C"：链接错误复现与修复（dll）
│   └── compat_header/              __cplusplus 兼容头文件
└── 04_const/                       const：C vs C++ 全对比 + 报错示例
```

## 七、已知的编码小知识（本机中文 Windows）

- `.bat` 脚本是 **GBK 编码 + CRLF**（中文 Windows cmd 的标准姿势，直接双击即可）
- 源码 `.c/.cpp` 是 **UTF-8**（VS Code 默认，中文注释正常）
- 编译器报错里引用源码行时中文注释可能显示乱码（GBK 控制台显示 UTF-8 字节），
  不影响演示——报错信息本身是英文
