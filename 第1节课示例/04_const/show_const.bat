@echo off

setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件第 4 节：const 的两副面孔 —— 同样代码，两种结果
echo ==============================================================
echo  先抛悬念：下面两个 main 的代码一字不差，结果却不同！

echo.
echo ---------- 1) C 版：常变量（贴了封条的门，撬棍能撬开） ----------
gcc const_c\main.c -o const_c\const_c.exe
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )
const_c\const_c.exe

echo.
echo ---------- 2) C++ 版：真常量（编译期替换，内存改了也不看） ----------
g++ const_cpp\main.cpp -o const_cpp\const_cpp.exe
if errorlevel 1 ( echo [失败] 编译出错！ & popd & exit /b 1 )
const_cpp\const_cpp.exe
echo    ^>^> 同一根撬棍：C 打印 20 20，C++ 打印 10 20！
echo       C++ 编译器在编译阶段把 a 直接替换成了 10（printf 那行等于写死 10）。

echo.
echo ---------- 3) 真常量才能定义数组长度 ----------
echo  [C]   error_array_in_c.c  预期编译报错：
gcc -c error_array_in_c.c -o error_array_in_c.o
if errorlevel 1 ( echo    ^>^> [符合预期] C 的 const 是常变量，不是常量表达式！
) else ( echo    [意外] 竟然编译通过了？！
)
echo  [C++] ok_array_in_cpp.cpp 预期编译通过并运行：
g++ ok_array_in_cpp.cpp -o ok_array.exe && .\ok_array.exe

echo.
echo ---------- 4) const 必须初始化吗？ ----------
echo  [C]   ok_const_no_init.c  预期编译通过（但毫无意义）：
gcc -c ok_const_no_init.c -o ok_const_no_init.o
if errorlevel 1 ( echo    [意外] C 里不该报错！
) else ( echo    ^>^> [符合预期] C 编译器不要求初始化，但 a 再也没法赋值，没意义。
)
echo  [C++] error_const_no_init.cpp 预期编译报错：
g++ -c error_const_no_init.cpp -o error_const_no_init.o
if errorlevel 1 ( echo    ^>^> [符合预期] C++ 的 const 是真常量，必须给初始值！
) else ( echo    [意外] 竟然编译通过了？！
)

popd
endlocal
