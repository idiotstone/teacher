# -*- coding: utf-8 -*-
"""生成第12节课示例的 bat 脚本：GBK 编码 + CRLF 换行（中文 Windows cmd 标准）

与第1节课的差异：本节程序输出含中文（人名等），故在运行 exe 前后
临时 chcp 65001 / chcp 936：
  - echo 的中文提示始终处于 GBK 代码页（bat 文件为 GBK，不会被切页打断行解析）
  - 程序运行在 UTF-8 代码页（源码 UTF-8，输出中文正常）
"""

from pathlib import Path

BASE = Path(__file__).resolve().parent.parent / "第12节课示例"

# 优先使用 PATH；若尚未重开终端，则动态查找 winget 安装目录。
# 不写死用户名、盘符、包目录后缀或 GCC 版本。
MINGW_SETUP = r'''where g++ >nul 2>&1
if errorlevel 1 if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
where g++ >nul 2>&1
if errorlevel 1 if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"
where g++ >nul 2>&1
if errorlevel 1 (
    for /d %%P in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_*") do (
        if exist "%%~fP\mingw64\bin\g++.exe" set "PATH=%%~fP\mingw64\bin;%PATH%"
    )
)
'''

# 运行"会输出中文的 exe"的辅助写法：切 UTF-8 -> 运行 -> 切回 GBK
def run_cn(exe_and_args):
    return (
        "chcp 65001 >nul\n"
        f"{exe_and_args}\n"
        "chcp 936 >nul\n"
    )

BAT_FILES = {
    "00_env/check_env.bat": """@echo off
setlocal
""" + MINGW_SETUP + """pushd "%~dp0.."

echo ==============================================================
echo  第12节课 环境自检
echo ==============================================================
echo.
echo [1] g++ 版本
g++ --version
echo.
echo [2] 编译器路径
where g++
echo.
echo --------------------------------------------------------------
echo  若提示找不到 g++：先运行根目录 00_setup_and_check.cmd；
echo  安装完成后重新打开终端。
echo --------------------------------------------------------------
popd
endlocal
""",

    "01_composition_inherit/show_01.bat": """@echo off
setlocal
""" + MINGW_SETUP + """pushd "%~dp0"

echo ==============================================================
echo  课件 1.2 / 1.3：组合 vs 继承
echo ==============================================================
echo.
echo [1] 组合：生日是人类的一部分（A a 作为成员变量）
g++ composition.cpp -o composition.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("composition.exe") + """echo.
echo [2] 继承：学生是人类的一种（class B : public A）
g++ inheritance.cpp -o inheritance.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("inheritance.exe") + """echo.
echo --------------------------------------------------------------
echo  结论：a part of 设计成组合（成员对象）
echo        a kind of 设计成继承（public 继承）
echo --------------------------------------------------------------
popd
endlocal
""",

    "02_access_control/show_02.bat": """@echo off
setlocal
""" + MINGW_SETUP + """pushd "%~dp0"

echo ==============================================================
echo  课件 2.1 / 2.2：继承方式与访问限定
echo ==============================================================
echo.
echo [1] 公有继承：访问限定 + sizeof
echo.
g++ public_inherit.cpp -o public_inherit.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("public_inherit.exe") + """echo.
echo [2] 内存布局：观察当前编译器的实际结果
echo.
g++ memory_layout.cpp -o memory_layout.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("memory_layout.exe") + """echo.
echo [3] 三种继承方式：static_assert 编译期验证
echo.
g++ -std=c++17 three_ways.cpp -o three_ways.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("three_ways.exe") + """echo.
echo [4] 报错示例 1：派生类访问基类 private
echo.
g++ -c error_base_private.cpp
echo.
echo [5] 报错示例 2：外部访问 protected
echo.
g++ -c error_outer_access.cpp

echo.
echo --------------------------------------------------------------
echo  结论：基类 private 位于基类子对象中，但派生类不能直接访问；
echo        只有 public 继承对外保持 is-a 关系。
echo --------------------------------------------------------------
popd
endlocal
""",

    "03_ctor_dtor/show_03.bat": """@echo off
setlocal
""" + MINGW_SETUP + """pushd "%~dp0"

echo ==============================================================
echo  课件 3.1 / 3.2：派生类对象的构造与析构
echo ==============================================================
echo.
echo [1] 正确示例：显式调用基类构造，观察构造/析构顺序
echo.
g++ ctor_dtor.cpp -o ctor_dtor.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("ctor_dtor.exe") + """echo.
echo [2] 报错示例 1：派生类直接初始化基类成员 _name
echo.
g++ -c error_init_base_member.cpp
echo.
echo [3] 报错示例 2：基类无默认构造，派生类未显式调用
echo.
g++ -c error_no_default_ctor.cpp

echo.
echo --------------------------------------------------------------
echo  结论：构造 先基类后派生类；析构 先派生类后基类。
echo        基类成员必须在初始化列表里显式调用基类构造函数初始化。
echo --------------------------------------------------------------
popd
endlocal
""",

    "04_polymorphism_teaser/show_04.bat": """@echo off
setlocal
""" + MINGW_SETUP + """pushd "%~dp0"

echo ==============================================================
echo  选讲彩蛋：动物园程序员面试（运行时多态）
echo ==============================================================
echo.
g++ -std=c++17 -Wall -Wextra -pedantic polymorphism_teaser.cpp -o polymorphism_teaser.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
""" + run_cn("polymorphism_teaser.exe") + """echo.
echo --------------------------------------------------------------
echo  结论：继承让对象成为一家人，虚函数让对象说自己的话。
echo --------------------------------------------------------------
popd
endlocal
""",

    "run_all.bat": """@echo off
setlocal
pushd "%~dp0"

echo ==============================================================
echo  第12节课 一键演示（继承主线 + 多态彩蛋）
echo ==============================================================
echo.
call "00_env\\check_env.bat"
echo.
call "01_composition_inherit\\show_01.bat"
echo.
call "02_access_control\\show_02.bat"
echo.
call "03_ctor_dtor\\show_03.bat"
echo.
call "04_polymorphism_teaser\\show_04.bat"

echo.
echo 全部演示完成。
popd
endlocal
""",
}

for rel, content in BAT_FILES.items():
    path = BASE / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    data = content.replace("\n", "\r\n").encode("gbk")
    path.write_bytes(data)
    print(f"OK  {rel}  ({len(data)} bytes, GBK+CRLF)")
