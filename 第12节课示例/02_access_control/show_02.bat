@echo off
setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0"

echo ==============================================================
echo  课件 2.1 / 2.2：继承方式与访问限定
echo ==============================================================
echo.
echo [1] 公有继承：访问限定 + sizeof
echo.
g++ public_inherit.cpp -o public_inherit.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
chcp 65001 >nul
public_inherit.exe
chcp 936 >nul
echo.
echo [2] 内存布局：基类成员在前，private 也占内存
echo.
g++ memory_layout.cpp -o memory_layout.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
chcp 65001 >nul
memory_layout.exe
chcp 936 >nul
echo.
echo [3] 三种继承方式：static_assert 编译期验证
echo.
g++ -std=c++17 three_ways.cpp -o three_ways.exe
if errorlevel 1 ( echo [失败] 编译出错 & popd & exit /b 1 )
chcp 65001 >nul
three_ways.exe
chcp 936 >nul
echo.
echo [4] 报错示例 1：派生类访问基类 private
echo.
g++ -c error_base_private.cpp
echo.
echo [5] 报错示例 2：外部访问 protected
echo.
g++ -c error_outer_access.cpp

echo.
echo --------------------------------------------------------------
echo  结论：基类 private 能继承但不可访问；
echo        只有 public 继承对外保持 is-a 关系。
echo --------------------------------------------------------------
popd
endlocal
