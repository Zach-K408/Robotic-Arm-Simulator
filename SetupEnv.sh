#!/bin/bash

echo "=== MECH 524 Robot Sim: Setting up Environment ==="

# Update Linux Package List
echo "[1/3] Updating package lists..."
sudo apt update

# Install Build Tools (Compiler & CMake)
echo "[2/3] Installing Build Tools (CMake, Make, G++)..."
sudo apt install -y cmake build-essential

# Install System Libraries (OpenGL & GLFW)
# Install GLFW here
echo "[3/3] Installing Graphics Drivers (OpenGL, GLFW, GLM)..."
sudo apt install -y libgl1-mesa-dev libglfw3-dev libglm-dev
echo "=== Setup Complete! You can now run ./run.sh ==="

# Install Google Test (GTest)
sudo apt-get install libgtest-dev