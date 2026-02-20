#!/bin/bash

# BB-authenticator Build Script
# Compiles the project in Release mode

set -e

echo "================================"
echo "BB-authenticator Build"
echo "================================"
echo ""

# Check for CMake
if ! command -v cmake &> /dev/null; then
    echo "❌ CMake not found!"
    echo "Please install CMake from: https://cmake.org/download/"
    exit 1
fi
echo "✓ CMake found"

# Check for Visual Studio build tools
if ! command -v msbuild &> /dev/null && ! command -v devenv &> /dev/null; then
    echo "❌ Visual Studio build tools not found!"
    echo "Please install Visual Studio 2022 with C++ tools."
    exit 1
fi
echo "✓ Visual Studio build tools found"

echo ""
echo "Building project in Release mode with optimizations..."
echo ""

# Create build directory if it doesn't exist
mkdir -p build
cd build

# Generate build files with optimization flags
echo "Generating CMake files with optimizations (LTO, /O2)..."
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release

# Build the project with parallel compilation
NUM_JOBS=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 1)
echo "Compiling with $NUM_JOBS parallel jobs..."
cmake --build . --config Release --parallel $NUM_JOBS

cd ..

echo ""
echo "✅ Build complete! (Optimized with LTO and /O2 flags)"
