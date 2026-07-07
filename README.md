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
- Download a recent **MinGW‑w64** ZIP archive from (https://winlibs.com/) (UCRT runtime release).
- Extract the ZIP to a location like `X:\A\GCC` (you can use any drive or folder).
- Inside you will find 'mingw64\bin\gcc.exe'
- Your GCC file path would be 'X:\A\GCC\mingw64\bin\gcc.exe'

#### Point the build script to your GCC path:

// Edit File: Build_File_Bundler_Windows.bat

Change the line to match your GCC path:
set "GCC=X:\A\GCC\mingw64\bin\gcc.exe"


## How To Build On Linux

#### Get the compiler GCC (MinGW‑w64)

run install_gcc.sh:
  - this installs GCC, make, GDB debugger, git, and all the other build-essential stuff.

#### Run the build script: Build_File_Bundler_Linux.sh


