@echo off
chcp 936 >nul
cd /d "%~dp0"
set "SRC=%~dp0"
if "%SRC:~-1%"=="\" set "SRC=%SRC:~0,-1%"
set "DST=D:\cpp\knowledge"

echo.
echo   ============================================
echo     C++ 学习知识库  --  同步到 D 盘
echo   ============================================
echo.
echo   来源 : %SRC%
echo   目标 : %DST%
echo.

if not exist "D:\cpp" goto nodir
if not exist "%DST%" mkdir "%DST%"
if /i "%~1"=="auto" goto docopy

echo   会把来源里最新的知识库覆盖到目标目录里。
echo   你自己另外放进那个目录的文件不会被动。
echo.
set /p ans=  继续吗？(输入 Y 回车) 
if /i not "%ans%"=="Y" goto cancel

:docopy
echo.
echo   正在复制，请稍等...
robocopy "%SRC%" "%DST%" /E /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 goto failed

if exist "%DST%\cpp知识库.html" del /f /q "%DST%\cpp知识库.html"

echo.
echo   [完成] 已同步到  %DST%
echo   正在打开知识库...
start "" "%DST%\index.html"
goto end

:nodir
echo   [错误] 找不到 D:\cpp 目录，请确认 D 盘下有 cpp 这个文件夹。
goto end

:cancel
echo.
echo   已取消。
goto end

:failed
echo.
echo   [失败] 复制过程出错。
echo   如果提示权限不足，试着右键本文件 - 以管理员身份运行。

:end
echo.
if /i not "%~1"=="auto" pause
