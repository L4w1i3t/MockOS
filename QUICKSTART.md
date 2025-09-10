# MockOS Quick Start Guide

# MockOS Quick Start Guide

## 🚀 Getting Started

### Prerequisites

#### Windows (MSYS2/MinGW - Recommended)
- Windows 10/11 with PowerShell 5.1+
- MSYS2 with MinGW64 toolchain
- CMake 3.16+
- Git

#### Linux/WSL
- Ubuntu 20.04+ or equivalent
- GCC 10+ or Clang 11+
- CMake 3.16+
- Git
- Make build system

### Environment Setup

#### Windows with MSYS2
1. **Install MSYS2** (if not already installed):
   ```powershell
   # Download from https://www.msys2.org/
   # Or use winget:
   winget install MSYS2.MSYS2
   ```

2. **Install build tools** in MSYS2 terminal:
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S mingw-w64-x86_64-cmake
   pacman -S mingw-w64-x86_64-make
   pacman -S git
   ```

3. **Add MSYS2 to PATH** (automatic via build script)

#### Linux/WSL Setup
```bash
# Ubuntu/Debian
sudo apt update
sudo apt install build-essential cmake git ninja-build

# Fedora/RHEL
sudo dnf install gcc-c++ cmake git ninja-build

# Arch Linux
sudo pacman -S base-devel cmake git ninja
```

### Quick Setup

1. **Clone and enter directory:**
   ```bash
   git clone <repository-url>
   cd MockOS
   ```

2. **Build the project:**
   
   **Windows (PowerShell):**
   ```powershell
   # Automated build (detects MSYS2 automatically)
   .\build.ps1 -BuildType Debug
   
   # Or specify build type
   .\build.ps1 -BuildType Release
   ```
   
   **Linux/WSL:**
   ```bash
   # Quick build
   mkdir build && cd build
   cmake .. -G Ninja
   ninja -j$(nproc)
   
   # Or with Make
   mkdir build && cd build
   cmake ..
   make -j$(nproc)
   ```

3. **Run MockOS:**
   ```bash
   # Windows
   .\build\bin\mockos.exe --debug
   
   # Linux
   ./build/bin/mockos --debug
   ```

## 🏗️ Development Workflow

### Building Options

#### Windows (PowerShell)
```powershell
# Debug build with verbose output
.\build.ps1 -BuildType Debug -Verbose

# Release build
.\build.ps1 -BuildType Release

# Clean build (removes build directory first)
.\build.ps1 -Clean -BuildType Debug

# Build specific target
.\build.ps1 -BuildType Debug -Target mockos

# Build with specific generator
.\build.ps1 -BuildType Debug -Generator "MinGW Makefiles"
```

#### Linux/WSL
```bash
# Debug build
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)

# Release build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Clean build
rm -rf build
mkdir build && cd build
cmake ..
make -j$(nproc)

# Build with Ninja (faster)
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Debug
ninja -j$(nproc)

# Build specific target
make mockos -j$(nproc)
```

#### Manual CMake (Cross-platform)
```bash
# Configure
cmake -B build -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build build --parallel

# Install (optional)
cmake --install build --prefix ./install
```

### Running MockOS

#### Command Line Options
```bash
# Basic run
./mockos

# With debug output
./mockos --debug

# Headless mode (no UI)
./mockos --no-ui

# Custom memory and CPU settings
./mockos -m 2048 -c 4 --debug

# Boot from file
./mockos --boot boot.img

# Show help
./mockos --help
```

#### Development Tools
```bash
# MockOS Assembler
./build/bin/masm input.asm -o output.bin

# MockOS Debugger  
./build/bin/mdbg program.bin -b 0x1000

# MockOS Profiler
./build/bin/mprof program.bin -t -m
```

### Available Commands in MockOS Terminal
- `help` - Show all commands
- `ls` - List directory contents
- `pwd` - Show current directory
- `echo <text>` - Print text
- `env` - Show environment variables
- `history` - Show command history
- `uname` - Show system info
- `clear` - Clear screen
- `exit` - Quit MockOS

## 📁 Project Structure Overview

```
MockOS/
├── src/
│   ├── cpu/           # x86-64 CPU emulation
│   ├── memory/        # Memory management
│   ├── kernel/        # Kernel core
│   ├── filesystem/    # Virtual file system
│   ├── drivers/       # Device drivers
│   └── main.cpp       # Entry point
├── ui/                # Terminal interface
├── tests/             # Unit tests
├── tools/             # Development tools
└── docs/              # Documentation
```

## 🎯 Next Steps

1. **Explore the codebase**: Start with `src/main.cpp`
2. **Run the terminal**: Try the built-in commands
3. **Add a feature**: See `docs/DEVELOPMENT.md` for guidelines
4. **Write tests**: Check `tests/` directory for examples
5. **Read the docs**: Full documentation in `docs/`

## 🐛 Troubleshooting

### Build Issues

#### Windows MSYS2 Issues
```powershell
# Check if MSYS2 is installed and in PATH
where gcc
where mingw32-make

# If not found, run environment check
.\check-environment.ps1

# Manually add MSYS2 to PATH for current session
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
```

#### Common Build Problems
```bash
# CMake not found
# Windows: Add CMake to PATH or reinstall
# Linux: sudo apt install cmake

# Compiler not found
# Windows: Install MSYS2 MinGW64 toolchain
# Linux: sudo apt install build-essential

# Make command not found
# Windows: Use mingw32-make.exe instead of make
# Linux: sudo apt install make

# Permission denied
# Windows: Run PowerShell as Administrator
# Linux: Check file permissions with ls -la

# Out of disk space
du -sh build/  # Check build directory size
```

#### Cleaning Build Environment
```bash
# Remove build directory
rm -rf build/

# Remove CMake cache
rm -f CMakeCache.txt
rm -rf CMakeFiles/

# Windows PowerShell clean
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
```

### Runtime Issues

#### MockOS Won't Start
```bash
# Check if executable was built
ls -la build/bin/mockos*

# Run with debug output
./mockos --debug --no-ui

# Check for missing libraries (Linux)
ldd build/bin/mockos

# Windows dependency check
# Use Dependency Walker or similar tool
```

#### Terminal Not Responding
```bash
# Force quit MockOS process
# Windows:
taskkill /f /im mockos.exe

# Linux:
pkill -f mockos
```

### Performance Issues
```bash
# Check system resources
# Windows: Task Manager
# Linux: top or htop

# Run with profiler
./build/bin/mprof ./build/bin/mockos -t -m

# Reduce memory usage
./mockos -m 256 --no-ui
```

## 📚 Learn More

- [Development Guide](docs/DEVELOPMENT.md) - Detailed development workflow
- [Contributing Guide](docs/CONTRIBUTING.md) - How to contribute
- [Architecture Overview](docs/ARCHITECTURE.md) - System design (TODO)

## 📝 Additional Resources

### MSYS2 Quick Reference
```bash
# Update MSYS2 packages
pacman -Syu

# Install additional tools
pacman -S mingw-w64-x86_64-gdb       # Debugger
pacman -S mingw-w64-x86_64-ninja     # Ninja build system
pacman -S mingw-w64-x86_64-clang     # Clang compiler

# Check installed packages
pacman -Q | grep mingw-w64-x86_64
```

### WSL Ubuntu Quick Reference
```bash
# Update system
sudo apt update && sudo apt upgrade

# Install additional development tools
sudo apt install valgrind gdb lldb
sudo apt install ninja-build
sudo apt install clang-format
sudo apt install doxygen graphviz

# Check installed tools
gcc --version
cmake --version
make --version
```

### Build Customization Examples
```bash
# Windows PowerShell - Custom build
.\build.ps1 -BuildType Release -Generator "Ninja" -Verbose

# Linux - Custom build with Clang
mkdir build && cd build
cmake .. -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Cross-platform - Install to custom location
cmake --build build --target install --prefix ./install

# Run tests only
cd build && ctest --verbose

# Build specific component
cmake --build build --target masm
```

Happy coding! 🎉
