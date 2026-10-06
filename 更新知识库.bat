@echo off
cd /d "%~dp0"

echo.
echo   ========================================
echo    C++ 学习知识库  --  更新
echo   ========================================
echo.

where python >nul 2>nul
if errorlevel 1 goto nopython

python "tools\build_wiki.py"
if errorlevel 1 goto failed

echo.
echo   [完成] 现在双击 index.html 就能看到新内容了。
goto end

:nopython
echo   [错误] 没有找到 python。
echo   请先安装 Python，或者直接让 Codex 帮你更新。
goto end

:failed
echo.
echo   [失败] 更新出错了，请把上面的信息发给 Codex。

:end
echo.
pause
