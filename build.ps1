# Build script: detects available compilers and builds project1.exe
param(
    [string]$Configuration = "Release"
)

Write-Host "Checking available C compilers..."

function Test-Compiler($name) {
    try { $cmd = Get-Command $name -ErrorAction Stop; return $true } catch { return $false }
}

$src = @(
    "src/list.c",
    "src/array_utils.c",
    "src/pass_demo.c",
    "src/main.c"
)

if (Test-Compiler "cl") {
    Write-Host "Using MSVC (cl)"
    & cl /std:c11 /W4 /O2 $src /Fe:project1.exe
}
elseif (Test-Compiler "gcc") {
    Write-Host "Using GCC"
    & gcc -std=c99 -Wall -Wextra -O2 $src -o project1.exe
}
elseif (Test-Compiler "clang") {
    Write-Host "Using Clang"
    & clang -std=c99 -Wall -Wextra -O2 $src -o project1.exe
}
else {
    Write-Host "No C compiler found in PATH. Install MSVC (Visual Studio), MinGW-w64 (GCC), or LLVM Clang."
    Write-Host "For MSVC, open 'Developer Command Prompt for VS' so 'cl' is available, then rerun this script."
    exit 1
}

if (Test-Path "project1.exe") {
    Write-Host "Build succeeded. Run with: .\\project1.exe"
} else {
    Write-Host "Build failed. See compiler output above."
    exit 1
}
