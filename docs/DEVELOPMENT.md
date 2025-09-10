# MockOS Development Workflow

This document outlines the development workflow for MockOS, an x86-64 operating system simulator.

## Project Structure

```
MockOS/
├── src/                    # Core source code
│   ├── cpu/               # x86-64 CPU emulation
│   ├── memory/            # Memory management
│   ├── kernel/            # Kernel core
│   ├── filesystem/        # Virtual file system
│   ├── drivers/           # Device drivers
│   ├── userspace/         # User programs
│   └── main.cpp           # Entry point
├── ui/                    # User interface
├── tests/                 # Unit and integration tests
├── docs/                  # Documentation
├── examples/              # Example programs
├── tools/                 # Development tools
│   ├── assembler/         # x86-64 assembler
│   ├── debugger/          # Debugger
│   └── profiler/          # Performance profiler
├── build.ps1              # Build script
└── CMakeLists.txt         # Build configuration
```

## Development Setup

### Prerequisites

1. **C++20 Compiler**
   - Windows: MSYS2 with MinGW-w64 (recommended) or WSL
   - Linux: GCC 10+ or Clang 11+
   - macOS: Xcode 12+ or Clang 11+

2. **Build Tools**
   - CMake 3.16+
   - Git
   - Make or Ninja build system

3. **Optional Tools**
   - Google Test (for testing)
   - Doxygen (for documentation)

### Initial Setup

#### Windows (MSYS2)

1. **Install MSYS2** from https://www.msys2.org/

2. **Install build tools** in MSYS2 terminal:
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S mingw-w64-x86_64-cmake  
   pacman -S mingw-w64-x86_64-make
   pacman -S git
   ```

3. **Clone the repository**:
   ```bash
   git clone <repository-url> MockOS
   cd MockOS
   ```

#### Linux/WSL

1. **Install dependencies**:
   ```bash
   # Ubuntu/Debian
   sudo apt update
   sudo apt install build-essential cmake git ninja-build
   
   # Fedora/RHEL
   sudo dnf install gcc-c++ cmake git ninja-build
   
   # Arch Linux
   sudo pacman -S base-devel cmake git ninja
   ```

2. **Clone the repository**:
   ```bash
   git clone <repository-url> MockOS
   cd MockOS
   ```

2. Build the project:
   ```powershell
   # Windows
   .\build.ps1 -BuildType Debug -Test

   # Linux/macOS
   mkdir build && cd build
   cmake -DCMAKE_BUILD_TYPE=Debug ..
   make -j$(nproc)
   ```

## Development Workflow

### 1. Feature Development

1. **Create a feature branch:**
   ```bash
   git checkout -b feature/cpu-instruction-set
   ```

2. **Implement the feature:**
   - Write code following the project conventions
   - Add unit tests for new functionality
   - Update documentation if necessary

3. **Test locally:**
   ```powershell
   .\build.ps1 -BuildType Debug -Test
   ```

4. **Commit changes:**
   ```bash
   git add .
   git commit -m "Add x86-64 instruction set implementation"
   ```

### 2. Testing Strategy

#### Unit Tests
- Located in `tests/` directory
- Test individual components in isolation
- Use Google Test framework
- Run with: `ctest --build-config Debug`

#### Integration Tests
- Test component interactions
- Verify system-level functionality
- Include performance benchmarks

#### Manual Testing
- Run MockOS with different configurations
- Test UI responsiveness
- Verify debugging tools

### 3. Code Quality

#### Coding Standards
- C++20 features encouraged
- RAII and smart pointers
- Consistent naming conventions:
  - Classes: `PascalCase`
  - Functions/variables: `snake_case`
  - Constants: `UPPER_SNAKE_CASE`
  - Private members: trailing underscore `member_`

#### Code Review Process
1. Create pull request
2. Automated CI checks
3. Peer review
4. Address feedback
5. Merge after approval

### 4. Debugging Workflow

#### Built-in Debugger
```bash
./mockos --debug
(mockos-dbg) help
(mockos-dbg) break 0x401000
(mockos-dbg) run
(mockos-dbg) step
(mockos-dbg) registers
(mockos-dbg) memory 0x401000 16
```

#### External Debugging
- Use GDB/LLDB for native debugging
- Built-in MockOS debugger (mdbg) for OS-level debugging
- Memory sanitizers for debugging

### 5. Performance Optimization

#### Profiling
```bash
./tools/profiler/mockos-profiler --trace-cpu --trace-memory
```

#### Optimization Areas
1. CPU instruction emulation speed
2. Memory access patterns
3. I/O operations
4. Process scheduling efficiency

## Build Configurations

### Debug Build
- Full debugging symbols
- All assertions enabled
- Slower execution, better debugging

```powershell
.\build.ps1 -BuildType Debug
```

### Release Build
- Optimized for performance
- Minimal debugging info
- Fast execution

```powershell
.\build.ps1 -BuildType Release
```

### Profile Build
- Performance profiling enabled
- Moderate optimization
- Profiling instrumentation

```powershell
.\build.ps1 -BuildType RelWithDebInfo
```

## Component Development Guidelines

### CPU Emulation (`src/cpu/`)
- Implement x86-64 instruction set systematically
- Focus on accuracy over speed initially
- Add comprehensive tests for each instruction
- Document instruction behavior

### Memory Management (`src/memory/`)
- Implement virtual memory with paging
- Support memory protection
- Provide debugging interfaces
- Optimize for common access patterns

### Kernel (`src/kernel/`)
- Implement core OS services
- Process scheduling and management
- System call interface
- Interrupt handling

### File System (`src/filesystem/`)
- Virtual file system abstraction
- Multiple file system support
- POSIX-like interface
- Performance optimizations

### User Interface (`ui/`)
- Terminal interface
- Debugging commands
- System monitoring
- User-friendly error messages

## Testing Workflow

### Running Tests
```powershell
# Run all tests
.\build.ps1 -Test

# Run specific test suite
cd build
ctest -R "CPUTests" --verbose

# Run with memory checking (Linux)
valgrind --tool=memcheck ./mockos_tests
```

### Adding New Tests
1. Create test file in appropriate `tests/` subdirectory
2. Include in CMakeLists.txt
3. Follow existing test patterns
4. Test both success and failure cases

## Documentation

### API Documentation
- Use Doxygen comments
- Document all public interfaces
- Include usage examples

### Architecture Documentation
- High-level design documents
- Component interaction diagrams
- Performance characteristics

### User Documentation
- Command-line options
- Built-in terminal commands
- Configuration options

## Release Process

### Version Numbering
- Semantic versioning (MAJOR.MINOR.PATCH)
- Development versions: X.Y.Z-dev
- Release candidates: X.Y.Z-rc.N

### Release Steps
1. Update version numbers
2. Update CHANGELOG.md
3. Run full test suite
4. Create release branch
5. Tag release
6. Build release packages
7. Update documentation

## Troubleshooting

### Common Build Issues
1. **CMake not found**: Install CMake 3.16+
2. **Compiler errors**: Ensure C++20 support
3. **Test failures**: Check for missing dependencies

### Runtime Issues
1. **Segmentation faults**: Use debugger or sanitizers
2. **Performance issues**: Use profiling tools
3. **Memory leaks**: Use memory debugging tools

## Contributing

1. Fork the repository
2. Create feature branch
3. Make changes with tests
4. Submit pull request
5. Address review feedback

See CONTRIBUTING.md for detailed guidelines.
