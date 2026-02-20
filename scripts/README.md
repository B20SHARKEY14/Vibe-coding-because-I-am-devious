# Build Automation Scripts

This folder contains shell scripts that automate the build and deployment process for BB-authenticator.

## Available Scripts

### `install-dependencies.sh`
Installs ALL required dependencies and NuGet packages.

**Usage:**
```bash
bash scripts/install-dependencies.sh
```

or via Makefile:
```bash
make setup
```

**What it does:**
- ✅ Checks for and installs CMake
- ✅ Checks for and installs Git
- ✅ Verifies Visual Studio 2022 (guides you to install if missing)
- ✅ Downloads and installs NuGet CLI
- ✅ Installs Microsoft.Windows.CppWinRT NuGet package
- ✅ Installs Microsoft.WindowsAppSDK NuGet package

**On Windows:** Automatically installs most tools via Chocolatey or manual downloads

**On WSL2:** Guides you through WSL-specific setup

**On Linux/macOS:** Provides information about cross-compilation or VM options

### `build.sh`
Compiles the project in Release mode.

**Usage:**
```bash
bash scripts/build.sh
```

or via Makefile:
```bash
make build
```

**What it does:**
- Verifies CMake and Visual Studio tools are available
- Creates build directory
- Generates CMake build files
- Compiles the project
- Outputs executable to `build/Release/WinUIApp.exe`

### `run.sh`
Launches the compiled application.

**Usage:**
```bash
bash scripts/run.sh
```

or via Makefile:
```bash
make run
```

**What it does:**
- Verifies the executable exists
- Launches `build/Release/WinUIApp.exe`

### `clean.sh`
Removes all build artifacts and temporary files.

**Usage:**
```bash
bash scripts/clean.sh
```

or via Makefile:
```bash
make clean
```

**What it does:**
- Removes `build/` directory
- Removes `.vs/` directory
- Clears CMake cache files
- Cleans intermediate build files

## Using the Makefile

The **Makefile** orchestrates all these scripts with convenient targets:

### Setup and Build
```bash
make install      # Full setup: install dependencies → build → ready to run
make setup        # Just install dependencies
make build        # Build in Release mode
make debug        # Build in Debug mode
```

### Running and Cleaning
```bash
make run          # Launch the application
make rebuild      # Clean and build again
make clean        # Remove all build artifacts
```

### Information
```bash
make help         # Show all available commands
make status       # Check build status
make tree         # View project structure
```

## Quick Start

1. **First time setup:**
   ```bash
   make install
   ```

2. **Run the app:**
   ```bash
   make run
   ```

3. **After making changes:**
   ```bash
   make build && make run
   ```

4. **Clean everything:**
   ```bash
   make clean
   ```

## Platform Support

- ✅ **Windows** - Full support with Visual Studio 2022
- ⚠️ **WSL2** - Supported with Windows development tools
- ❌ **Linux/macOS** - Cross-compilation required (advanced)

## Troubleshooting

### "CMake not found"
Install CMake from: https://cmake.org/download/

### "Visual Studio 2022 not found"
Download and install from: https://visualstudio.microsoft.com/vs/
Make sure to select "Desktop development with C++" workload.

### "NuGet packages not found"
Try running:
```bash
make clean
make setup
make build
```

### Permission denied when running scripts
Make sure scripts are executable:
```bash
chmod +x scripts/*.sh
```

The Makefile automatically does this, but if running scripts directly, you may need to set permissions manually.

## Customization

You can modify the shell scripts to:
- Change build configurations
- Add additional dependencies
- Customize NuGet package versions
- Add custom build steps

Each script is well-commented and easy to modify!
