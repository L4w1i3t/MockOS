# MockOS Quick Start Guide

## 🚀 Getting Started

### Prerequisites
- Windows with PowerShell 5.1+
- Visual Studio 2019/2022 with C++ tools OR GCC 10+/Clang 11+
- CMake 3.16+
- Git

### Quick Setup

1. **Open the workspace in VS Code:**
   ```
   Open MockOS.code-workspace in VS Code
   ```

2. **Build the project:**
   ```powershell
   .\build.ps1 -BuildType Debug
   ```

3. **Run MockOS:**
   ```powershell
   .\build\Debug\mockos.exe --debug
   ```

## 🏗️ Development Workflow

### Building
```powershell
# Debug build
.\build.ps1 -BuildType Debug

# Release build  
.\build.ps1 -BuildType Release

# Clean build
.\build.ps1 -Clean -BuildType Debug

# Build and run tests
.\build.ps1 -BuildType Debug -Test
```

### VS Code Integration
- **Ctrl+Shift+P** → "Tasks: Run Task" → "Build MockOS (Debug)"
- **F5** to debug
- **Ctrl+Shift+\`** to open terminal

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
- Ensure you have a C++20 compatible compiler
- Check that CMake is in your PATH
- Try a clean build: `.\build.ps1 -Clean`

### Runtime Issues
- Check that mockos.exe was built successfully
- Try running with `--debug` flag for more output
- Check the terminal for error messages

## 📚 Learn More

- [Development Guide](docs/DEVELOPMENT.md) - Detailed development workflow
- [Contributing Guide](docs/CONTRIBUTING.md) - How to contribute
- [Architecture Overview](docs/ARCHITECTURE.md) - System design (TODO)

Happy coding! 🎉
