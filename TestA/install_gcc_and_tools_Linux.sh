#!/bin/bash
# Install GCC and essential build tools on Debian/Ubuntu (Raspberry Pi OS)

echo "Updating package lists..."
sudo apt update

echo "Installing build-essential (includes GCC, make, etc.)..."
sudo apt install -y build-essential

echo "Installing additional useful tools (GDB debugger, git)..."
sudo apt install -y gdb git

echo "Checking GCC version..."
gcc --version

echo "Done! GCC is ready to use."