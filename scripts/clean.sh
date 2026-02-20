#!/bin/bash

# BB-authenticator Clean Script
# Removes all build artifacts and temporary files

echo "================================"
echo "BB-authenticator Clean"
echo "================================"
echo ""

echo "Removing build artifacts..."

# Remove build directories
if [ -d "build" ]; then
    rm -rf build
    echo "✓ Removed build/"
fi

# Remove NuGet packages (optional)
if [ -d "packages" ]; then
    echo "Note: Run 'rm -rf packages' to also remove NuGet packages"
fi

# Remove intermediate files
if [ -d ".vs" ]; then
    rm -rf .vs
    echo "✓ Removed .vs/"
fi

# Remove CMake cache files
find . -name "CMakeCache.txt" -delete 2>/dev/null && echo "✓ Removed CMakeCache.txt"
find . -name "CMakeFiles" -type d -exec rm -rf {} + 2>/dev/null || true
find . -name "cmake_install.cmake" -delete 2>/dev/null && echo "✓ Removed cmake files"

echo ""
echo "✅ Clean complete!"
echo ""
echo "To remove all NuGet packages as well, run:"
echo "  rm -rf packages"
