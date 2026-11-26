@echo off

setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 2.3：inline 在 debug / release 下到底生不生效？
echo  debug   = -O0 （要支持断点调试，保留函数调用）
echo  release = -O2 （真刀真枪优化，函数体直接展开）
echo ==============================================================

echo.
echo ---------- 1) debug 版本 (-O0)：找 "call ... sum" ----------
g++ -O0 -c inline_debug_vs_release.cpp -o inline_O0.o
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )
objdump -d -Mintel inline_O0.o | findstr "_Z3sumii"
echo    ^>^> 能看到 call   ...^<_Z3sumii^>  —— inline 没生效，函数调用还在！

echo.
echo ---------- 2) release 版本 (-O2)：再找 "call ... sum" ----------
g++ -O2 -c inline_debug_vs_release.cpp -o inline_O2.o
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )
objdump -d -Mintel inline_O2.o | findstr "_Z3sumii"
echo    ^>^> 只剩 printf 的 call，call sum 不见了 —— 函数体被直接展开成加法！

echo.
echo ---------- 3) 递归函数：加了 inline 也白搭 ----------
g++ -O2 -c recursive_inline.cpp -o recursive_O2.o
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )
objdump -d -Mintel recursive_O2.o | findstr /i "fib"
echo    ^>^> 即便 -O2，factorial 调用自己的 call 依然在 ——
echo       展开几次只有运行时才知道，编译阶段不知道，编译器放弃展开。

echo.
echo ---------- 顺便跑一下运行结果 ----------
g++ -O2 inline_debug_vs_release.cpp -o inline_demo.exe && .\inline_demo.exe
g++ -O2 recursive_inline.cpp -o recursive_demo.exe && .\recursive_demo.exe

popd
endlocal
