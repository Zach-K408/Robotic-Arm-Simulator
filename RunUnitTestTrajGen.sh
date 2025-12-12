#!/bin/bash

# Create Build Folder if it doesn't exist
if [ ! -d "build" ]; then
  mkdir build
fi

# Go in build
cd build

# Configure (CMake)
# We hide the output unless there is an error
cmake .. 

# Compile (Make)
# The '-j' flag makes it compile faster using all CPU cores
make -j$(nproc)

# Check if compile succeeded
if [ $? -eq 0 ]; then
  echo "=== Build Successful. Launching UnitTest for Trajectory Generation... ==="
  ./UnitTestTrajGen
else
  echo "=== Build Failed! Check errors above. ==="
fi
