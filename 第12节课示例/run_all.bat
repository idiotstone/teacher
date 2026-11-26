@echo off
setlocal
pushd "%~dp0"

echo ==============================================================
echo  第12节课 一键演示（继承与构造析构）
echo ==============================================================
echo.
call "00_env\check_env.bat"
echo.
call "01_composition_inherit\show_01.bat"
echo.
call "02_access_control\show_02.bat"
echo.
call "03_ctor_dtor\show_03.bat"

echo.
echo 全部演示完成。
popd
endlocal
