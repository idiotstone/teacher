@echo off

setlocal
rem —— 自动定位 MinGW-w64 (WinLibs GCC 16) 工具链 ——
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 1.4：sum(10) 和 sum(10,20) 生成的指令一模一样吗？
echo  （x64 下第二个整型参数走 edx 寄存器，0x14 就是 20）
echo ==============================================================
echo.
g++ -O0 -c asm_default_args.cpp -o asm_default_args.o
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )

rem -S 混合显示源码和汇编，-Mintel 用 Intel 语法（和课件风格一致）
objdump -d -Mintel asm_default_args.o

echo.
echo --------------------------------------------------------------
echo  看点：main 里 4 次调用 sum，传 b 的指令分别是——
echo    sum(10, 20) : mov edx, 0x14     （14h = 20）
echo    sum(10)     : mov edx, 0x14     ← 一模一样！默认值是编译器填的
echo    sum(x, y)   : 先从内存取 y 再放 edx，多一条指令
echo    sum(x)      : 直接 mov edx, 0x14，少一条指令（变量vs常量的差别）
echo --------------------------------------------------------------

popd
endlocal
