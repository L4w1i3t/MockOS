# Contributing to MockOS

Thank you for your interest in contributing to MockOS! This document provides guidelines for contributing to the project.

## Code of Conduct

By participating in this project, you agree to abide by our Code of Conduct:

- Be respectful and inclusive
- Focus on constructive feedback
- Help create a welcoming environment
- Report unacceptable behavior

## Getting Started

### Development Environment Setup

1. **Fork and Clone**
   ```bash
   git clone https://github.com/yourusername/MockOS.git
   cd MockOS
   ```

2. **Build and Test**
   ```powershell
   .\build.ps1 -BuildType Debug -Test
   ```

3. **Verify Setup**
   ```bash
   ./build/mockos --help
   ```

### Development Workflow

1. Create a feature branch: `git checkout -b feature/your-feature`
2. Make your changes
3. Write tests for new functionality
4. Ensure all tests pass
5. Submit a pull request

## Contribution Guidelines

### Code Style

#### C++ Guidelines
- **C++20 Standard**: Use modern C++ features
- **Memory Management**: Prefer smart pointers and RAII
- **Error Handling**: Use exceptions for error conditions
- **Const Correctness**: Mark methods const when appropriate

#### Naming Conventions
```cpp
// Classes and Structs
class MemoryManager { };
struct ProcessInfo { };

// Functions and Methods
void execute_instruction();
bool is_valid_address();

// Variables
int process_count;
std::string file_name;

// Constants
const int MAX_PROCESSES = 1024;
constexpr size_t PAGE_SIZE = 4096;

// Private Members (trailing underscore)
class Example {
private:
    int value_;
    std::string name_;
};

// Namespaces
namespace MockOS {
    // Implementation
}
```

#### File Organization
```cpp
// Header files (.hpp)
#pragma once

#include <system_headers>
#include "project_headers.hpp"

namespace MockOS {
    // Declarations
}

// Source files (.cpp)
#include "corresponding_header.hpp"

#include <system_headers>
#include "other_project_headers.hpp"

namespace MockOS {
    // Implementations
}
```

### Documentation

#### Code Documentation
Use Doxygen-style comments:

```cpp
/**
 * @brief Manages virtual memory for the operating system
 * 
 * The MemoryManager class provides virtual memory management
 * including page allocation, mapping, and protection.
 */
class MemoryManager {
public:
    /**
     * @brief Allocates a new virtual memory page
     * @param address Virtual address to map (0 for automatic allocation)
     * @param protection Memory protection flags
     * @return Virtual address of allocated page, or 0 on failure
     */
    uint64_t allocate_page(uint64_t address = 0, 
                          MemoryProtection protection = MemoryProtection::RW);
};
```

#### Commit Messages
Follow conventional commit format:
```
type(scope): brief description

Detailed explanation if necessary.

Fixes #123
```

Types: `feat`, `fix`, `docs`, `style`, `refactor`, `test`, `chore`

Examples:
- `feat(cpu): add x86-64 SSE instruction support`
- `fix(memory): resolve page fault handling bug`
- `docs(readme): update build instructions`

### Testing

#### Unit Tests
Every new feature should include unit tests:

```cpp
#include <gtest/gtest.h>
#include "cpu/x86_64_cpu.hpp"

namespace MockOS {
namespace {

class CPUTest : public ::testing::Test {
protected:
    void SetUp() override {
        cpu_ = std::make_unique<X86_64_CPU>();
    }
    
    std::unique_ptr<X86_64_CPU> cpu_;
};

TEST_F(CPUTest, RegisterAccess) {
    cpu_->set_register("rax", 0x1234567890ABCDEF);
    EXPECT_EQ(cpu_->get_register("rax"), 0x1234567890ABCDEF);
}

TEST_F(CPUTest, InstructionExecution) {
    // Test instruction execution
    Instruction mov_instr = /* ... */;
    EXPECT_TRUE(cpu_->execute_instruction(mov_instr));
}

} // namespace
} // namespace MockOS
```

#### Integration Tests
Test component interactions:

```cpp
TEST(IntegrationTest, CPUMemoryInteraction) {
    auto memory = std::make_unique<MemoryManager>(1024 * 1024);
    auto cpu = std::make_unique<X86_64_CPU>();
    
    cpu->set_memory_interface(memory.get());
    
    // Test CPU can access memory through interface
    uint64_t test_value = 0x1234567890ABCDEF;
    uint64_t address = 0x1000;
    
    EXPECT_TRUE(memory->write(address, test_value));
    
    uint64_t read_value;
    EXPECT_TRUE(memory->read(address, read_value));
    EXPECT_EQ(read_value, test_value);
}
```

### Pull Request Process

#### Before Submitting
1. **Rebase on latest main**:
   ```bash
   git fetch origin
   git rebase origin/main
   ```

2. **Run full test suite**:
   ```powershell
   .\build.ps1 -BuildType Debug -Test
   .\build.ps1 -BuildType Release -Test
   ```

3. **Check code formatting**:
   ```bash
   # Use clang-format if available
   find src -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i
   ```

#### Pull Request Template
```markdown
## Description
Brief description of changes made.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Testing
- [ ] Unit tests added/updated
- [ ] Integration tests pass
- [ ] Manual testing performed

## Checklist
- [ ] Code follows project style guidelines
- [ ] Self-review of code completed
- [ ] Code is properly documented
- [ ] Tests added for new functionality
- [ ] All tests pass locally
```

## Component-Specific Guidelines

### CPU Emulation
- **Accuracy First**: Implement instructions correctly before optimizing
- **Comprehensive Testing**: Test all instruction variants and edge cases
- **Documentation**: Document instruction behavior and implementation notes
- **Modularity**: Keep instruction implementations separate and testable

Example contribution:
```cpp
// Add new instruction implementation
bool X86_64_CPU::execute_add_instruction(const Instruction& instr) {
    // Implementation with thorough error checking
    // Update flags according to x86-64 specification
    // Add comprehensive tests
}
```

### Memory Management
- **Thread Safety**: Consider multi-threading implications
- **Performance**: Profile memory access patterns
- **Debugging**: Provide detailed error messages and debug info
- **Standards Compliance**: Follow virtual memory best practices

### Kernel Services
- **POSIX Compatibility**: Implement POSIX-like interfaces where applicable
- **Error Handling**: Provide meaningful error codes and messages
- **Resource Management**: Ensure proper cleanup and resource tracking
- **Security**: Consider privilege separation and access control

### User Interface
- **Usability**: Design for developer and user convenience
- **Accessibility**: Support standard terminal features
- **Documentation**: Provide help text for all commands
- **Testing**: Test UI components with various inputs

## Review Process

### What Reviewers Look For
1. **Correctness**: Does the code work as intended?
2. **Style**: Does it follow project conventions?
3. **Testing**: Are there adequate tests?
4. **Documentation**: Is the code well-documented?
5. **Performance**: Are there obvious performance issues?
6. **Security**: Are there potential security concerns?

### Review Timeline
- **Initial Review**: Within 2-3 business days
- **Follow-up**: Within 1-2 business days for updates
- **Approval**: After all feedback is addressed

### Addressing Feedback
1. Read all feedback carefully
2. Ask for clarification if needed
3. Make requested changes
4. Respond to comments explaining your changes
5. Re-request review when ready

## Release Process

### Feature Freeze
Before releases, we enter feature freeze:
- Only bug fixes accepted
- Documentation updates encouraged
- Performance improvements considered case-by-case

### Version Compatibility
- **Major Version**: Breaking API changes
- **Minor Version**: New features, backward compatible
- **Patch Version**: Bug fixes, backward compatible

## Getting Help

### Communication Channels
- **Issues**: For bug reports and feature requests
- **Discussions**: For general questions and ideas
- **Pull Requests**: For code review and collaboration

### Mentorship
New contributors can request mentorship:
- Code review assistance
- Architecture guidance
- Best practices coaching
- Career development advice

### Resources
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [x86-64 Architecture Documentation](https://software.intel.com/content/www/us/en/develop/articles/intel-sdm.html)
- [Operating Systems Concepts](https://www.os-book.com/)
- [CMake Documentation](https://cmake.org/documentation/)

## Recognition

Contributors are recognized in:
- CONTRIBUTORS.md file
- Release notes
- Project documentation
- Annual contributor highlights

Thank you for contributing to MockOS!
