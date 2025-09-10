# Check Development Environment
# This script checks what development tools are available for MockOS

param(
    [switch]$ShowAll
)

function Write-Status($Message, $Status) {
    $color = if ($Status) { "Green" } else { "Red" }
    $symbol = if ($Status) { "[OK]" } else { "[MISSING]" }
    Write-Host "$symbol $Message" -ForegroundColor $color
}

function Test-Command($Command) {
    try {
        $null = Get-Command $Command -ErrorAction Stop
        return $true
    } catch {
        return $false
    }
}

function Test-MSYS2 {
    $msys2Paths = @(
        "C:\msys64\mingw64\bin\gcc.exe",
        "${env:ProgramFiles}\msys64\mingw64\bin\gcc.exe"
    )
    
    foreach ($path in $msys2Paths) {
        if (Test-Path $path) {
            return $true
        }
    }
    return $false
}

Write-Host "MockOS Development Environment Check" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host

# Check CMake
$hasCMake = Test-Command "cmake"
Write-Status "CMake" $hasCMake
if ($hasCMake -and $ShowAll) {
    try {
        $cmakeVersion = (cmake --version | Select-Object -First 1) -replace "cmake version ", ""
        Write-Host "  Version: $cmakeVersion" -ForegroundColor Gray
    } catch { }
}

# Check Git
$hasGit = Test-Command "git"
Write-Status "Git" $hasGit
if ($hasGit -and $ShowAll) {
    try {
        $gitVersion = (git --version) -replace "git version ", ""
        Write-Host "  Version: $gitVersion" -ForegroundColor Gray
    } catch { }
}

# Check compilers
$hasGCC = Test-Command "gcc"
Write-Status "GCC Compiler" $hasGCC
if ($hasGCC -and $ShowAll) {
    try {
        $gccVersion = (gcc --version | Select-Object -First 1)
        Write-Host "  Version: $gccVersion" -ForegroundColor Gray
    } catch { }
}

$hasClang = Test-Command "clang"
Write-Status "Clang Compiler" $hasClang
if ($hasClang -and $ShowAll) {
    try {
        $clangVersion = (clang --version | Select-Object -First 1)
        Write-Host "  Version: $clangVersion" -ForegroundColor Gray
    } catch { }
}

# Check Clang
$hasClang = Test-Command "clang"
Write-Status "Clang Compiler" $hasClang
if ($hasClang -and $ShowAll) {
    try {
        $clangVersion = (clang --version | Select-Object -First 1)
        Write-Host "  Version: $clangVersion" -ForegroundColor Gray
    } catch { }
}

# Check MSYS2
$hasMSYS2 = Test-MSYS2
Write-Status "MSYS2 MinGW64" $hasMSYS2

# Check Make
$hasMake = Test-Command "make"
if (-not $hasMake) {
    $hasMake = Test-Command "mingw32-make"
}
Write-Status "Make Build System" $hasMake

# Check PowerShell
$psVersion = $PSVersionTable.PSVersion
Write-Status "PowerShell $psVersion" $true

Write-Host
Write-Host "Recommendations:" -ForegroundColor Yellow

if (-not $hasCMake) {
    Write-Host "- Install CMake from https://cmake.org/download/" -ForegroundColor Yellow
}

if (-not $hasGit) {
    Write-Host "- Install Git from https://git-scm.com/downloads" -ForegroundColor Yellow
}

if (-not $hasGCC -and -not $hasClang) {
    Write-Host "- Install MSYS2 with MinGW-w64 from https://www.msys2.org/" -ForegroundColor Yellow
    Write-Host "  Then run: pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake" -ForegroundColor Yellow
    Write-Host "- Or install Clang from https://llvm.org/" -ForegroundColor Yellow
    Write-Host "- Or use WSL with: sudo apt install build-essential cmake" -ForegroundColor Yellow
}

if (-not $hasMake) {
    Write-Host "- Install make via MSYS2: pacman -S mingw-w64-x86_64-make" -ForegroundColor Yellow
}

$hasCompiler = $hasGCC -or $hasClang
$canBuild = $hasCMake -and $hasCompiler -and $hasMake

Write-Host
if ($canBuild) {
    Write-Host "[OK] Your system should be able to build MockOS!" -ForegroundColor Green
    Write-Host "Try running: .\build.ps1 -BuildType Debug" -ForegroundColor Cyan
} else {
    Write-Host "[MISSING] Missing required tools for building MockOS" -ForegroundColor Red
    Write-Host "Please install the missing components above." -ForegroundColor Red
}

Write-Host
Write-Host "For detailed setup instructions, see:" -ForegroundColor Cyan
Write-Host "- QUICKSTART.md" -ForegroundColor Gray
Write-Host "- docs/DEVELOPMENT.md" -ForegroundColor Gray
