#!/bin/bash

# BB-authenticator Complete Setup Script
# Installs all required dependencies and NuGet packages

echo "================================"
echo "BB-authenticator Full Setup"
echo "================================"
echo ""

# Color codes
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Check if we're on Windows or WSL
if [[ "$OSTYPE" == "msys" || "$OSTYPE" == "cygwin" || "$OSTYPE" == "win32" ]]; then
    echo -e "${BLUE}Windows detected${NC} - Installing dependencies..."
    echo ""
    
    # ============ CMAKE ============
    echo -e "${YELLOW}[1/5] Checking CMake...${NC}"
    if ! command -v cmake &> /dev/null; then
        echo -e "${YELLOW}Installing CMake...${NC}"
        # Try to install via choco if available
        if command -v choco &> /dev/null; then
            choco install cmake -y
            echo -e "${GREEN}✓ CMake installed${NC}"
        else
            echo -e "${RED}❌ Chocolatey not found${NC}"
            echo "Install CMake manually from: https://cmake.org/download/"
            echo "Or install Chocolatey first: https://chocolatey.org/install"
        fi
    else
        echo -e "${GREEN}✓ CMake found${NC}"
    fi
    echo ""
    
    # ============ GIT ============
    echo -e "${YELLOW}[2/5] Checking Git...${NC}"
    if ! command -v git &> /dev/null; then
        echo -e "${YELLOW}Installing Git...${NC}"
        if command -v choco &> /dev/null; then
            choco install git -y
            echo -e "${GREEN}✓ Git installed${NC}"
        else
            echo "Install Git manually from: https://git-scm.com/download/win"
        fi
    else
        echo -e "${GREEN}✓ Git found${NC}"
    fi
    echo ""
    
    # ============ VISUAL STUDIO 2022 ============
    echo -e "${YELLOW}[3/5] Checking Visual Studio 2022...${NC}"
    if ! command -v devenv &> /dev/null; then
        echo -e "${RED}❌ Visual Studio 2022 not found${NC}"
        echo ""
        echo "Visual Studio 2022 is required but must be installed manually:"
        echo "1. Download from: https://visualstudio.microsoft.com/vs/"
        echo "2. Run the installer"
        echo "3. Select 'Desktop development with C++'"
        echo "4. Make sure to include:"
        echo "   - MSVC build tools"
        echo "   - Windows 11 SDK"
        echo "   - CMake tools for Windows"
        echo ""
        read -p "Press Enter after installing Visual Studio 2022..."
        
        if ! command -v devenv &> /dev/null; then
            echo -e "${RED}❌ Visual Studio 2022 still not found!${NC}"
            exit 1
        fi
    fi
    echo -e "${GREEN}✓ Visual Studio 2022 found${NC}"
    echo ""
    
    # ============ NUGET ============
    echo -e "${YELLOW}[4/5] Checking NuGet...${NC}"
    if ! command -v nuget &> /dev/null; then
        echo -e "${YELLOW}Installing NuGet CLI...${NC}"
        mkdir -p "$HOME/.nuget"
        
        if command -v curl &> /dev/null; then
            curl -L https://dist.nuget.org/win-x86-commandline/latest/nuget.exe -o "$HOME/.nuget/nuget.exe"
            export PATH="$HOME/.nuget:$PATH"
            echo -e "${GREEN}✓ NuGet installed${NC}"
        else
            echo -e "${RED}❌ Curl not found, cannot download NuGet${NC}"
            echo "Install curl or download NuGet manually from: https://www.nuget.org/downloads"
            exit 1
        fi
    else
        echo -e "${GREEN}✓ NuGet found${NC}"
    fi
    echo ""
    
    # ============ NUGET PACKAGES ============
    echo -e "${YELLOW}[5/5] Installing NuGet packages...${NC}"
    
    if [ ! -d "packages" ]; then
        mkdir packages
    fi
    
    echo "Installing Microsoft.Windows.CppWinRT..."
    nuget install Microsoft.Windows.CppWinRT -Version 2.0.231017.1 -OutputDirectory packages
    echo -e "${GREEN}✓ Microsoft.Windows.CppWinRT installed${NC}"
    echo ""
    
    echo "Installing Microsoft.WindowsAppSDK..."
    nuget install Microsoft.WindowsAppSDK -Version 1.3.230502000 -OutputDirectory packages
    echo -e "${GREEN}✓ Microsoft.WindowsAppSDK installed${NC}"
    echo ""
    
    # ============ SUCCESS ============
    echo -e "${GREEN}================================${NC}"
    echo -e "${GREEN}✅ Setup complete!${NC}"
    echo -e "${GREEN}================================${NC}"
    echo ""
    echo "All dependencies installed successfully!"
    echo ""
    echo "You can now build the project using:"
    echo -e "  ${BLUE}make build${NC}   - Build Release version"
    echo -e "  ${BLUE}make debug${NC}   - Build Debug version"
    echo -e "  ${BLUE}make run${NC}     - Run the application"
    echo ""

elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    echo -e "${YELLOW}Testing on Linux...${NC}"
    echo ""
    
    # Check for WSL
    if grep -qi microsoft /proc/version /proc/sys/kernel/osrelease 2>/dev/null; then
        echo -e "${BLUE}WSL2 detected!${NC}"
        echo ""
        echo "To build BB-authenticator on WSL2, you need to install:"
        echo ""
        echo "1. Install dependencies:"
        echo -e "   ${BLUE}sudo apt update${NC}"
        echo -e "   ${BLUE}sudo apt install -y build-essential cmake git curl${NC}"
        echo ""
        echo "2. Install Wine (to run Windows apps):"
        echo -e "   ${BLUE}sudo apt install -y wine wine32${NC}"
        echo ""
        echo "3. You still need Visual Studio 2022 on Windows side"
        echo "   OR use cross-compilation tools"
        echo ""
        echo "4. For best results, use native Windows with Visual Studio"
        echo ""
    else
        echo -e "${RED}❌ You're on native Linux${NC}"
        echo ""
        echo "BB-authenticator targets Windows only."
        echo ""
        echo "To build and run, you have these options:"
        echo "1. Use WSL2 (Windows Subsystem for Linux 2)"
        echo "2. Use a Windows virtual machine"
        echo "3. Implement Linux/cross-platform support (advanced)"
        echo ""
        echo "For WSL2 setup, install:"
        echo -e "   ${BLUE}sudo apt install -y build-essential cmake git${NC}"
        echo ""
    fi
    exit 1

elif [[ "$OSTYPE" == "darwin"* ]]; then
    echo -e "${RED}❌ macOS detected${NC}"
    echo ""
    echo "BB-authenticator targets Windows only."
    echo ""
    echo "To develop this project on macOS, consider:"
    echo "1. Using VMware Fusion or Parallels with Windows"
    echo "2. Using Boot Camp (Intel Macs only)"
    echo "3. Using Docker with Windows containers"
    echo ""
    echo "For native development, you could:"
    echo "1. Implement cross-platform support (major refactor)"
    echo "2. Use a different UI framework"
    echo ""
    exit 1

else
    echo -e "${RED}❌ Unknown OS: $OSTYPE${NC}"
    exit 1
fi
