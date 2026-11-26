@echo off

setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 3.3 extern "C"：C 写的库，C++ 来调用
echo  （课件里是 .so 动态库，Windows 对应 .dll，故事完全一样）
echo ==============================================================

echo.
echo ---------- 1) 用 C 编译器把 sumlib.c 打成动态库 ----------
gcc -shared -o sumlib.dll sumlib.c
if errorlevel 1 ( echo [失败] 打库出错！ & popd & exit /b 1 )
echo    库里的导出符号：
nm sumlib.dll | findstr "sum"
echo    ^>^> C 编译器生成的符号就是 sum，干干净净一个名字。

echo.
echo ---------- 2) C++ 直接调用（不加 extern "C"）：链接报错！ ----------
g++ main_broken.cpp sumlib.dll -o broken.exe
if errorlevel 1 (
    echo    ^>^> [符合预期] 链接器在找 _Z3sumii（相当于课件说的 sum_int_int），
    echo       而库里只有 sum —— 拿着 A 家的钥匙开 B 家的门，当然打不开！
) else (
    echo    [意外] 竟然链接通过了？！
)

echo.
echo ---------- 3) 声明括进 extern "C"：一把就开 ----------
g++ main_fixed.cpp sumlib.dll -o fixed.exe
if errorlevel 1 ( echo [失败] 链接出错！ & popd & exit /b 1 )
.\fixed.exe
echo    ^>^> 告诉 C++ 编译器"这几位是 C 国来的外宾，按 C 国规矩报名字"，成功！

popd
endlocal
