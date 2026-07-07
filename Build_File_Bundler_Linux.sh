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