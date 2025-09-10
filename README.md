# MockOS - x86-64 Operating System Simulator

MockOS is an esoteric operating system (EsOS) that simulates/mimics an x86-64 operating system without being tied to actual hardware. It provides a complete simulation environment for understanding OS concepts and experimenting with system-level programming.

## Features

- **x86-64 CPU Emulation**: Full instruction set simulation
- **Memory Management**: Virtual memory, paging, segmentation
- **Process Management**: Process scheduling, context switching
- **File System**: Virtual file system with multiple FS support
- **Device Drivers**: Simulated hardware device drivers
- **User Interface**: Terminal and graphical interfaces
- **Development Tools**: Assembler, debugger, profiler

## Architecture

```
MockOS/
├── src/
│   ├── cpu/           # x86-64 CPU emulation
│   ├── memory/        # Memory management subsystem
│   ├── kernel/        # Kernel core (scheduler, IPC, syscalls)
│   ├── filesystem/    # Virtual file system
│   ├── drivers/       # Device drivers
│   ├── userspace/     # User programs and libraries
│   └── main.cpp       # Entry point
├── ui/                # User interface components
├── tests/             # Unit and integration tests
├── docs/              # Documentation
├── examples/          # Example programs
└── tools/             # Development and debugging tools
```

## Quick Start

### Prerequisites

- C++20 compatible compiler (GCC 10+, Clang 11+)
- CMake 3.16+
- Git
- Make or Ninja build system

### Building

#### Windows (MSYS2/MinGW)
```bash
# Using the automated build script
./build.ps1

# Or manually:
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make -j$(nproc)
```

#### Linux/WSL
```bash
# Install dependencies (Ubuntu/Debian)
sudo apt update
sudo apt install build-essential cmake git

# Build
mkdir build
cd build
cmake ..
make -j$(nproc)
```

#### Cross-platform Manual Build
```bash
mkdir build
cd build
cmake ..
cmake --build . --parallel
```

### Running

```bash
./mockos [options]
```

## Development Workflow

1. **Setup**: Initialize development environment
2. **Build**: Compile the project
3. **Test**: Run unit tests and integration tests
4. **Debug**: Use built-in debugger tools
5. **Profile**: Analyze performance

## Contributing

Please read [CONTRIBUTING.md](docs/CONTRIBUTING.md) for details on our code of conduct and the process for submitting pull requests.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- Intel x86-64 Architecture documentation
- Operating Systems concepts and design principles
- Various OS emulation and virtualization projects
