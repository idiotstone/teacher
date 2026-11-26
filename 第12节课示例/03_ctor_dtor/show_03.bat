@echo off
setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 3.1 / 3.2：派生类对象的构造与析构
echo ==============================================================
echo.
echo [1] 正确示例：显式调用基类构造，观察构造/析构顺序
echo.
g++ ctor_dtor.cpp -o ctor_dtor.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
chcp 65001 >nul
ctor_dtor.exe
chcp 936 >nul
echo.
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
