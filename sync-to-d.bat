@echo off
chcp 936 >nul
cd /d "%~dp0"
set "SRC=%~dp0"
if "%SRC:~-1%"=="\" set "SRC=%SRC:~0,-1%"
set "DST=D:\cpp\knowledge"

echo.
echo   ============================================
echo      C++ 学习知识库  --  更新并同步到 D 盘
echo   ============================================
echo.
echo   来源 : %SRC%
echo   目标 : %DST%
echo.

if not exist "D:\cpp" goto nodir
if not exist "%DST%" mkdir "%DST%"

if /i "%~1"=="auto" goto doupdate

echo   会先按 D:\cpp\scripts 里最新的代码重新生成网页，再覆盖到目标目录。
echo   你自己另外放进那个目录的文件不会被动。
echo.
set /p ans=  继续吗？(输入 Y 回车) 
if /i not "%ans%"=="Y" goto cancel

:doupdate

if not exist "%SRC%\inbox" goto noinbox
echo   正在把 inbox 里的新代码并入 D:\cpp\scripts ...
robocopy "%SRC%\inbox" "D:\cpp\scripts" *.cpp *.h /XO /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 echo   [提示] 新代码没复制成功（可能权限不足），本次只用已有代码生成。
:noinbox
echo.
echo   正在更新网页内容...
where python >nul 2>nul
if errorlevel 1 goto nopython
python "tools\build_wiki.py"
if errorlevel 1 goto buildfailed

:docopy
echo.
echo   正在复制，请稍等...
robocopy "%SRC%" "%DST%" /E /XD ".git" /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 goto failed

if exist "%DST%\cpp知识库.html" del /f /q "%DST%\cpp知识库.html"

echo.
echo   [完成] 已更新并同步到  %DST%
echo   正在打开知识库...
start "" "%DST%\index.html"
goto end

:nodir
echo   [错误] 找不到 D:\cpp 目录，请确认 D 盘下有 cpp 这个文件夹。
goto end

:nopython
echo   [提示] 没找到 python，跳过「更新」这一步，只做同步。
goto docopy

:buildfailed
echo   [失败] 重新生成网页时出错，请把上面的信息发给 Codex。
goto end

:cancel
echo   已取消。
goto end

:failed
echo   [失败] 复制过程出错。
echo   如果提示权限不足，试着右键本文件 - 以管理员身份运行。

:end
echo.
if /i not "%~1"=="auto" pause
