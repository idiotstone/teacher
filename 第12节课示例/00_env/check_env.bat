@echo off
setlocal
set "MINGW=C:\Users\78262\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW%;%PATH%"
pushd "%~dp0.."

echo ==============================================================
echo  第12节课 环境自检
echo ==============================================================
echo.
echo [1] g++ 版本（应为 16.2.0 MinGW-W64）
g++ --version
echo.
echo [2] 编译器路径
where g++
echo.
echo --------------------------------------------------------------
echo  若提示找不到 g++：VS Code 是装编译器前开的，彻底退出重开；
echo  或把上面 MINGW 路径临时加进 PATH。
echo --------------------------------------------------------------
popd
endlocal
