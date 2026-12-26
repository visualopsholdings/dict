#!/bin/bash

# Build script for dict project
echo "Building dict project with cmake --build build -j8"

# Check if build directory exists
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir build
fi

# Configure and build
cd build
cmake .. && cmake --build . -j8

echo "Build completed!"