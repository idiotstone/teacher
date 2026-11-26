@echo off

setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 3.4 __cplusplus：一个头文件，C 和 C++ 都能用
echo ==============================================================
echo  mylib.h 里 #ifdef __cplusplus 保护 extern "C"：
echo    C   编译器：不认识 __cplusplus，extern "C" 整段跳过
echo    C++ 编译器：认识，自动按 C 符号规则链接库里的函数

echo.
echo ---------- 1) 先用 C 编译器把库做出来（mylib.o 的符号是 C 规则） ----------
gcc -c mylib.c -o mylib.o
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )
nm mylib.o | findstr /i "showMsg add"

echo.
echo ---------- 2) C 使用者：include 同一个头文件 ----------
gcc use_c.c mylib.o -o use_c.exe
if errorlevel 1 ( echo [失败] 链接出错！ & popd & exit /b 1 )
.\use_c.exe

echo.
echo ---------- 3) C++ 使用者：还是 include 同一个头文件 ----------
g++ use_cpp.cpp mylib.o -o use_cpp.exe
if errorlevel 1 ( echo [失败] 链接出错！ & popd & exit /b 1 )
.\use_cpp.exe
echo    ^>^> 两边链接的都是同一个 C 编译的 mylib.o —— 这就是开源库头文件的通用套路。

echo.
echo ---------- 4) 动手实验：把 mylib.h 里的 #ifdef __cplusplus ----------
echo            保护临时删掉再编译第 3 步，立刻复现 main_broken 的链接错误！

popd
endlocal
