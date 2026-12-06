@echo off
chcp 65001 > nul

echo [LetoUI] Собираем проект...
setlocal enabledelayedexpansion
cd /d "%~dp0" || exit /b !errorlevel!
call preset_setup.bat LetoUI win-debug || exit /b !errorlevel!
call preset_setup.bat LetoUI stm32f411xe-debug || exit /b !errorlevel!
endlocal
