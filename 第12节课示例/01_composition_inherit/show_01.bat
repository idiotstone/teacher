@echo off
setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 1.2 / 1.3：组合 vs 继承
echo ==============================================================
echo.
echo [1] 组合：生日是人类的一部分（A a 作为成员变量）
g++ composition.cpp -o composition.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
chcp 65001 >nul
composition.exe
chcp 936 >nul
echo.
echo [2] 继承：学生是人类的一种（class B : public A）
g++ inheritance.cpp -o inheritance.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
chcp 65001 >nul
inheritance.exe
chcp 936 >nul
echo.
echo --------------------------------------------------------------
echo  结论：a part of 设计成组合（成员对象）
echo        a kind of 设计成继承（public 继承）
echo --------------------------------------------------------------
popd
endlocal
