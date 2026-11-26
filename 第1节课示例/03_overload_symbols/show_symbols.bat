@echo off

setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 3.2：函数重载的原理 —— 函数符号（名字修饰）
echo ==============================================================

echo.
echo ---------- 0) C 里写 4 个同名函数：直接"重定义"报错 ----------
gcc -c error_overload_in_c.c -o error_overload_in_c.o
if errorlevel 1 (
    echo    ^>^> [符合预期] C 编译器：符号只看函数名，4 个 compare 必然冲突！
) else (
    echo    [意外] 竟然编译通过了？！
)

echo.
echo ---------- 1) C 编译器生成的函数符号：就是函数名本身 ----------
gcc -c compare_c_one.c -o compare_c_one.o
nm compare_c_one.o | findstr " T "
echo    ^>^> 符号就是 compare（64 位 MinGW 无前导下划线，32 位环境是 _compare）

echo.
echo ---------- 2) C++ 编译器生成的函数符号（GCC 名字修饰） ----------
g++ -c symbols_only.cpp -o symbols_only.o
nm symbols_only.o | findstr " T "
echo    还原成"人话"（demangle，等价于 c++filt）：
nm -C symbols_only.o | findstr " T "
echo    ^>^> 同名函数 + 不同参数列表 = 4 个不同符号，各回各家，这就是重载的原理！
echo       课件写的 compare_int_int 是概念符号；真实的 GCC 修饰是 _Z7compareii。

echo.
echo ---------- 3) 加映：MSVC 风格的名字修饰（clang++ 按 MSVC ABI 编译） ----------
if exist "C:\Program Files\LLVM\bin\clang++.exe" (
    "C:\Program Files\LLVM\bin\clang++.exe" -c symbols_only.cpp -o symbols_only_ms.obj 2>nul
    "C:\Program Files\LLVM\bin\llvm-nm.exe" symbols_only_ms.obj | findstr " T "
    echo    ^>^> ?compare@@YA_NHH@Z 这种是 MSVC 修饰规则 —— 和 GCC 风格不同，
    echo       但原理一样：把"函数名+参数类型"都编进符号里。
) else (
    echo    （未安装 LLVM/clang++，跳过本步）
)

echo.
echo ---------- 4) 运行重载示例：编译器按实参自动选版本 ----------
g++ overload.cpp -o overload.exe && .\overload.exe

popd
endlocal
