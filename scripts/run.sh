#!/bin/bash

# BB-authenticator Run Script
# Executes the compiled application

set -e

echo "Starting BB-authenticator..."
echo ""

# Check if release build exists
if [ ! -f "build/Release/WinUIApp.exe" ]; then
    echo "❌ Executable not found!"
    echo "Please build the project first with: make build"
    exit 1
fi

# Run the application
echo "Launching application..."
./build/Release/WinUIApp.exe

echo ""
echo "Application closed."
