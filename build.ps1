# Development Build Script for MockOS
# This script sets up the development environment and builds the project

param(
    [string]$BuildType = "Debug",
    [switch]$Clean,
    [switch]$Test,
    [switch]$Install,
    [string]$Generator = ""
)

$ErrorActionPreference = "Stop"

# Colors for output
function Write-ColorOutput($ForegroundColor) {
    if ($Host.UI.RawUI.ForegroundColor) {
        $fc = $host.UI.RawUI.ForegroundColor
        $host.UI.RawUI.ForegroundColor = $ForegroundColor
        if ($args) {
            Write-Output $args
        } else {
            $input | Write-Output
        }
        $host.UI.RawUI.ForegroundColor = $fc
    } else {
        if ($args) {
            Write-Output $args
        } else {
            $input | Write-Output
        }
    }
}

function Write-Info($message) {
    Write-ColorOutput Cyan "INFO: $message"
}

function Write-Success($message) {
    Write-ColorOutput Green "SUCCESS: $message"
}

function Write-Error($message) {
    Write-ColorOutput Red "ERROR: $message"
}

# Project paths
$ProjectRoot = Split-Path $MyInvocation.MyCommand.Path
$BuildDir = Join-Path $ProjectRoot "build"
$BinDir = Join-Path $BuildDir "bin"

Write-Info "MockOS Development Build Script"
Write-Info "Project Root: $ProjectRoot"
Write-Info "Build Type: $BuildType"

# Clean build directory if requested
if ($Clean -and (Test-Path $BuildDir)) {
    Write-Info "Cleaning build directory..."
    Remove-Item -Recurse -Force $BuildDir
    Write-Success "Build directory cleaned"
}

# Create build directory
if (!(Test-Path $BuildDir)) {
    Write-Info "Creating build directory..."
    New-Item -ItemType Directory -Path $BuildDir | Out-Null
}

# Set up environment
Set-Location $BuildDir

# Check for CMake
try {
    $cmakeVersion = cmake --version | Select-Object -First 1
    Write-Info "Found CMake: $cmakeVersion"
} catch {
    Write-Error "CMake not found. Please install CMake 3.16 or later."
    exit 1
}

# Auto-detect generator if not specified
if ([string]::IsNullOrEmpty($Generator)) {
    # Add MSYS2 to PATH first
    $msys2Path = "C:\msys64\mingw64\bin"
    if (Test-Path $msys2Path) {
        $env:PATH = "$msys2Path;$env:PATH"
        Write-Info "Added MSYS2 to PATH: $msys2Path"
    }
    
    # Check for Visual Studio first
    $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vsWhere) {
        $vsInstallations = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($vsInstallations) {
            $Generator = "Visual Studio 17 2022"
            Write-Info "Auto-detected: Visual Studio 2022"
        }
    }
    
    # If no Visual Studio, check for MSYS2/MinGW
    if ([string]::IsNullOrEmpty($Generator)) {
        # Check for mingw32-make.exe specifically (this is what MSYS2 installs)
        $msys2Paths = @(
            "C:\msys64\mingw64\bin",
            "C:\msys64\usr\bin",
            "${env:ProgramFiles}\msys64\mingw64\bin",
            "${env:ProgramFiles}\msys64\usr\bin"
        )
        
        $makeFound = $false
        foreach ($path in $msys2Paths) {
            # Check for mingw32-make.exe (the actual executable MSYS2 installs)
            if (Test-Path "$path\mingw32-make.exe") {
                $env:PATH = "$path;$env:PATH"
                $makeFound = $true
                Write-Info "Found mingw32-make.exe in: $path"
                break
            }
            # Also check for standard make.exe
            if (Test-Path "$path\make.exe") {
                $env:PATH = "$path;$env:PATH"
                $makeFound = $true
                Write-Info "Found make.exe in: $path"
                break
            }
        }
        
        if ($makeFound) {
            try {
                $gccVersion = gcc --version 2>$null | Select-Object -First 1
                if ($gccVersion) {
                    $Generator = "MinGW Makefiles"
                    Write-Info "Auto-detected: GCC with MinGW Makefiles"
                    Write-Info "GCC Version: $gccVersion"
                }
            } catch { }
        }
    }
    
    # Check for Ninja as alternative
    if ([string]::IsNullOrEmpty($Generator)) {
        try {
            $ninjaVersion = ninja --version 2>$null
            if ($ninjaVersion) {
                $Generator = "Ninja"
                Write-Info "Auto-detected: Ninja build system"
            }
        } catch { }
    }
    
    # Default fallback to Unix Makefiles if we have GCC
    if ([string]::IsNullOrEmpty($Generator)) {
        try {
            $gccVersion = gcc --version 2>$null | Select-Object -First 1
            if ($gccVersion) {
                $Generator = "Unix Makefiles"
                Write-Info "Using: Unix Makefiles with GCC"
                Write-Info "GCC Version: $gccVersion"
            }
        } catch { }
    }
    
    # Final fallback
    if ([string]::IsNullOrEmpty($Generator)) {
        Write-Error "No suitable build system found"
        Write-Info "Please install one of:"
        Write-Info "  1. Visual Studio Community 2022"
        Write-Info "  2. MSYS2 with MinGW-w64 (ensure it's in PATH)"
        Write-Info "  3. Ninja build system"
        exit 1
    }
}

# Verify compiler availability
try {
    if ($Generator -like "*Visual Studio*") {
        # Check for Visual Studio
        $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
        if (Test-Path $vsWhere) {
            $vsInstallations = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
            if ($vsInstallations) {
                Write-Info "Found Visual Studio installation: $vsInstallations"
            } else {
                Write-Error "Visual Studio with C++ tools not found"
                Write-Info "Please install one of the following:"
                Write-Info "  1. Visual Studio Community 2022 with 'Desktop development with C++' workload"
                Write-Info "     Download: https://visualstudio.microsoft.com/vs/community/"
                Write-Info "  2. Build Tools for Visual Studio 2022 with 'C++ build tools' workload"
                Write-Info "     Download: https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2022"
                Write-Info "  3. Run: .\check-environment.ps1 to see what's installed"
                exit 1
            }
        } else {
            Write-Error "Visual Studio Installer not found"
            Write-Info "Please install Visual Studio Community 2022 or Build Tools for Visual Studio 2022"
            Write-Info "Download: https://visualstudio.microsoft.com/downloads/"
            exit 1
        }
    } elseif ($Generator -like "*MinGW*" -or $Generator -like "*Ninja*") {
        # Check for GCC or Clang
        try {
            $gccVersion = gcc --version 2>$null | Select-Object -First 1
            if ($gccVersion) {
                Write-Info "Found GCC: $gccVersion"
            } else {
                throw "GCC not found"
            }
        } catch {
            try {
                $clangVersion = clang --version 2>$null | Select-Object -First 1
                if ($clangVersion) {
                    Write-Info "Found Clang: $clangVersion"
                } else {
                    throw "Clang not found"
                }
            } catch {
                Write-Error "No suitable C++ compiler found (GCC, Clang, or MSVC)"
                Write-Info "Please install one of:"
                Write-Info "  1. Visual Studio Community 2022 with C++ tools"
                Write-Info "  2. MinGW-w64 via MSYS2 (https://www.msys2.org/)"
                Write-Info "  3. Clang/LLVM (https://llvm.org/)"
                exit 1
            }
        }
    }
} catch {
    Write-Error "Error checking for compiler: $_"
    exit 1
}

# Configure project
Write-Info "Configuring project with CMake..."
try {
    if ($Generator -like "*Visual Studio*") {
        cmake -G $Generator -A x64 -DCMAKE_BUILD_TYPE=$BuildType ..
    } else {
        cmake -G $Generator -DCMAKE_BUILD_TYPE=$BuildType ..
    }
    
    if ($LASTEXITCODE -ne 0) {
        Write-Error "CMake configuration failed"
        exit 1
    }
    Write-Success "Project configured successfully"
} catch {
    Write-Error "Error during CMake configuration: $_"
    exit 1
}

# Build project
Write-Info "Building project..."
try {
    cmake --build . --config $BuildType --parallel
    
    if ($LASTEXITCODE -ne 0) {
        Write-Error "Build failed"
        exit 1
    }
    Write-Success "Build completed successfully"
} catch {
    Write-Error "Error during build: $_"
    exit 1
}

# Run tests if requested
if ($Test) {
    Write-Info "Running tests..."
    try {
        ctest --build-config $BuildType --output-on-failure
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Some tests failed"
            exit 1
        }
        Write-Success "All tests passed"
    } catch {
        Write-Error "Error running tests: $_"
        exit 1
    }
}

# Install if requested
if ($Install) {
    Write-Info "Installing..."
    try {
        cmake --install . --config $BuildType
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Installation failed"
            exit 1
        }
        Write-Success "Installation completed"
    } catch {
        Write-Error "Error during installation: $_"
        exit 1
    }
}

# Show build results
Write-Info "Build Summary:"
Write-Info "  Build Type: $BuildType"
Write-Info "  Generator: $Generator"

if (Test-Path $BinDir) {
    $executables = Get-ChildItem -Path $BinDir -Filter "*.exe" -File
    if ($executables) {
        Write-Info "  Executables built:"
        foreach ($exe in $executables) {
            Write-Info "    - $($exe.Name)"
        }
    }
}

Write-Success "Build script completed successfully!"

# Return to original directory
Set-Location $ProjectRoot
