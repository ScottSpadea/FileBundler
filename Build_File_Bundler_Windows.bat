
@echo off
set "GCC=X:\A\GCC\mingw64\bin\gcc.exe"
set "NAME=File_Bundler"

echo Compiling...
%GCC% %NAME%.c -o %NAME%.exe -std=c99 -O2 -Wall -Wno-missing-braces

if %ERRORLEVEL% == 0 (
    echo Build OK
    echo.
    echo Press any key to run...
    pause >nul
    %NAME%.exe
) else (
    echo Build FAILED
    pause
)
