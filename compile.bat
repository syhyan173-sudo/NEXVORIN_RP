@echo off
setlocal
cd /d "%~dp0"

set "PAWNCC=qawno\pawncc.exe"
set "SOURCE=gamemodes\main.pwn"
set "OUTPUT=gamemodes\main"

if not exist "%PAWNCC%" (
    echo [ERROR] Compiler not found: %PAWNCC%
    pause
    exit /b 1
)

echo Compiling %SOURCE% ...
echo.

"%PAWNCC%" -;+ -(+ -d3 -O1 -t4 ^
    -i"qawno\include" ^
    -i"qawno" ^
    -i"gamemodes" ^
    -o"%OUTPUT%" ^
    "%SOURCE%"

if errorlevel 1 (
    echo.
    echo [FAILED] Compilation failed.
    pause
    exit /b 1
)

echo.
echo [OK] Output: %OUTPUT%.amx
pause
