# BB-authenticator Build Guide

## System Requirements

- **OS**: Windows 10 (build 19041) or Windows 11
- **Visual Studio 2022** (Community, Professional, or Enterprise edition)
- **C++ Workload**: "Desktop development with C++" selected during installation
- **Windows SDK**: Version 10.0.22000.0 or later
- **.NET Desktop Runtime**: For NuGet and tooling support

## Initial Setup

### 1. Install Visual Studio 2022

Download from: https://visualstudio.microsoft.com/vs/

During installation, ensure you select:
- **Desktop development with C++**
- **Windows 10/11 SDK** (latest available)
- **CMake tools for Windows** (optional, for CMake builds)

### 2. Install NuGet Packages

This project requires C++/WinRT and the Windows App SDK.

#### Option A: Using NuGet Package Manager (Recommended)

1. In Visual Studio, go to **Tools** → **NuGet Package Manager** → **Package Manager Console**
2. Run these commands:

```powershell
Install-Package Microsoft.Windows.CppWinRT
Install-Package Microsoft.WindowsAppSDK
```

#### Option B: Manual Package Installation

1. Create a `packages.config` in the project root with:

```xml
<?xml version="1.0" encoding="utf-8"?>
<packages>
  <package id="Microsoft.Windows.CppWinRT" version="2.0.231017.1" targetFramework="native" />
  <package id="Microsoft.WindowsAppSDK" version="1.3.230502000" targetFramework="native" />
</packages>
```

2. Right-click the project → **Manage NuGet Packages** → Check for updates

## Building the Project

### Option 1: Visual Studio Build (Recommended)

1. Open `WinUIApp.vcxproj` in Visual Studio 2022
2. From the top menu: **Build** → **Build Solution** (or press Ctrl+Shift+B)
3. Choose your configuration:
   - **Debug**: For development and debugging
   - **Release**: For optimized production builds
4. Select your platform: **x86** or **x64** (x64 recommended)
5. Wait for the build to complete

### Option 2: CMake Build

```bash
# Navigate to project directory
cd path/to/WinUIApp

# Create build directory
mkdir build
cd build

# Generate build files
cmake .. -G "Visual Studio 17 2022" -A x64

# Build the project
cmake --build . --config Debug
cmake --build . --config Release
```

### Option 3: Command Line (MSBuild)

```cmd
# Navigate to project directory
cd path/to/WinUIApp

# Build for x64 Debug
msbuild WinUIApp.vcxproj /p:Configuration=Debug /p:Platform=x64

# Build for x64 Release
msbuild WinUIApp.vcxproj /p:Configuration=Release /p:Platform=x64
```

## Running the Application

### From Visual Studio

1. Click the **Start Debugging** button (green play icon) or press F5
2. The application window will launch

### From Command Line

```cmd
# Debug build
.\Debug\WinUIApp.exe

# Release build
.\Release\WinUIApp.exe
```

### From File Explorer

Navigate to `build\Debug\` or `build\Release\` and double-click `WinUIApp.exe`

## Troubleshooting

### Error: Cannot find "windowsapp.lib"

**Solution**: Ensure you have installed the Windows App SDK NuGet package:

```powershell
Install-Package Microsoft.WindowsAppSDK -Version 1.3.230502000
```

### Error: "C++/WinRT headers not found"

**Solution**: Install the C++/WinRT NuGet package:

```powershell
Install-Package Microsoft.Windows.CppWinRT -Version 2.0.231017.1
```

### Error: "Cannot open include file '< winrt/...>'"

**Solution**:
1. Verify NuGet packages are installed
2. In Visual Studio, go to **Tools** → **Options** → **NuGet Package Manager** → **General**
3. Click **Clear All NuGet Caches**
4. Rebuild the solution

### Linker Error: "unresolved external symbol"

**Solution**: Ensure your `.vcxproj` includes the correct library paths. Check:
1. Project Properties → **VC++ Directories** → **Library Directories**
2. Project Properties → **Linker** → **Input** → **Additional Dependencies**

### Application Won't Start

**Possible causes**:
- Missing Windows App SDK runtime (download from Microsoft Store)
- Incompatible Windows version (requires Windows 10 build 19041+)
- Missing DirectX 11 drivers

**Solution**:
1. Ensure Windows is up to date (run Windows Update)
2. Install Windows App Runtime from: https://aka.ms/windowsappsdk
3. Check Event Viewer for detailed error messages

## Advanced Configuration

### Enabling Debug Mode

In `WinUIApp.vcxproj`, under Debug configuration:

```xml
<ClCompile>
  <PreprocessorDefinitions>_DEBUG;%(PreprocessorDefinitions)</PreprocessorDefinitions>
</ClCompile>
```

### Increasing Warning Level

In `WinUIApp.vcxproj`:

```xml
<ClCompile>
  <WarningLevel>Level4</WarningLevel>
</ClCompile>
```

### Using Static Runtime

In `WinUIApp.vcxproj`:

```xml
<ClCompile>
  <RuntimeLibrary>MultiThreadedDebug</RuntimeLibrary>
</ClCompile>
```

## Additional Resources

- [Microsoft Learn: WinUI 3](https://learn.microsoft.com/windows/apps/winui/winui3/)
- [Microsoft Learn: C++/WinRT](https://learn.microsoft.com/windows/uwp/cpp-and-winrt-apis/)
- [Windows App SDK Documentation](https://learn.microsoft.com/windows/apps/windows-app-sdk/)
- [Visual Studio C++ Development](https://learn.microsoft.com/cpp/windows/overview-of-windows-programming)

## Tips & Best Practices

✓ Always build in Release mode for final distribution
✓ Use x64 platform for modern systems
✓ Keep NuGet packages up to date
✓ Enable /W4 (Level 4 warnings) for production code
✓ Test on Windows 10 for broader compatibility
✓ Use the debugger to step through code

Happy coding!
