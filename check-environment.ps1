# Check Development Environment
# This script checks what development tools are available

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

function Test-VSInstallation {
    $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vsWhere) {
        try {
            $installations = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
            return $installations.Count -gt 0
        } catch {
            return $false
        }
    }
    return $false
}

function Test-BuildTools {
    $buildTools = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC"
    return Test-Path $buildTools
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

# Check Visual Studio
$hasVS = Test-VSInstallation
Write-Status "Visual Studio with C++ tools" $hasVS

# Check Build Tools
$hasBuildTools = Test-BuildTools
Write-Status "Visual Studio Build Tools" $hasBuildTools

# Check alternative compilers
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

if (-not $hasVS -and -not $hasBuildTools -and -not $hasGCC -and -not $hasClang) {
    Write-Host "- Install Visual Studio Community 2022 with C++ tools" -ForegroundColor Yellow
    Write-Host "  OR install Build Tools for Visual Studio 2022" -ForegroundColor Yellow
    Write-Host "  OR install MinGW-w64 via MSYS2" -ForegroundColor Yellow
}

$hasCompiler = $hasVS -or $hasBuildTools -or $hasGCC -or $hasClang
$canBuild = $hasCMake -and $hasCompiler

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
