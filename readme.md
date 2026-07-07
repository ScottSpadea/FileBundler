# File Bundler

A cross‑platform command‑line tool that scans a directory (the one where the executable resides) and produces a single text file (`File_List.txt`) containing:

- A hierarchical listing of all directories and files.
- The full contents of every recognised text/source file
- currently `.txt`, `.c`, `.h`, `.bat`, `.cmd`, `.sh`, `.ps1`, and `.md`.

This is useful for sharing codebases, reviewing project structure, or feeding into LLMs and code analysis tools.

Just place File_Bundler.exe in a folder with an optional ignore.txt, and it will crawl all folders within that root folder, combining all text files into File_List.txt using the format:

// File: testFolder\HelloWorld.txt
Hello
world
// -- EOF --


## Features

- **Recursive scanning** – traverses all subdirectories.
- **Sorted output** – directories and files are listed alphabetically.
- **File contents bundled** – each file’s content is prefixed with a comment showing its relative path.
- **Cross‑platform** – compiles and runs on Windows (MinGW/MSVC) and Linux/macOS.
- **Self‑contained** – no external dependencies beyond the standard C library and system APIs.

---

## How to Build On Windows

#### Get the compiler GCC (MinGW‑w64)
- Download a recent **MinGW‑w64** ZIP archive from (https://winlibs.com/) (**UCRT runtime** release).
- Extract the ZIP to a location like `X:\A\GCC` (you can use any drive or folder).
- Inside you will find 'mingw64\bin\gcc.exe'
- Your GCC file path would be 'X:\A\GCC\mingw64\bin\gcc.exe'

#### Point the build script to your GCC path:

// File: WinBuild.bat

@echo off
set "GCC=X:\A\GCC\mingw64\bin\gcc.exe"
set "NAME=File_Bundler"

echo Compiling...
%GCC% %NAME%.c -o %NAME%.exe -std=c99 -O2 -Wall -Wno-missing-braces

if %ERRORLEVEL% == 0 (
    echo Build OK
    pause
    %NAME%.exe
) else (
    echo Build FAILED
    pause
)
// == EOF ==


## How To Build On Linux

#### Get the compiler GCC (MinGW‑w64)

run install_gcc.sh:
  - this installs GCC, make, GDB debugger, git, and all the other build-essential stuff.

#### Run the build script: LinuxBuild.sh

// File: LinuxBuild.sh

#!/bin/bash
# Linux build script for File_Bundler

# Change this if your gcc is not in PATH or you want a specific version
GCC="gcc"
NAME="File_Bundler"

echo "Compiling..."

# Compile with the same flags as on Windows
$GCC $NAME.c -o $NAME -std=c99 -O2 -Wall -Wno-missing-braces

# Check the exit code of the compiler
if [ $? -eq 0 ]; then
    echo "Build OK"
    echo
    # Wait for user input before running (optional)
    read -p "Press any key to run..." -n1 -s
    echo
    ./$NAME
else
    echo "Build FAILED"
    # Keep the terminal open so you can see the error
    read -p "Press any key to exit..." -n1 -s
    echo
fi
//== EOF ==

