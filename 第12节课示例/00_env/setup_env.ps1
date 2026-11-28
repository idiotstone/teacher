[CmdletBinding()]
param()

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

function Find-Gpp {
    $command = Get-Command g++.exe -ErrorAction SilentlyContinue
    if ($null -ne $command) {
        return $command.Source
    }

    $commonCandidates = @(
        "C:\msys64\ucrt64\bin\g++.exe",
        "C:\msys64\mingw64\bin\g++.exe"
    )
    foreach ($candidate in $commonCandidates) {
        if (Test-Path $candidate) {
            return $candidate
        }
    }

    $packageRoot = Join-Path $env:LOCALAPPDATA "Microsoft\WinGet\Packages"
    if (-not (Test-Path $packageRoot)) {
        return $null
    }

    $packages = Get-ChildItem -Path $packageRoot -Directory -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -like "BrechtSanders.WinLibs.POSIX.UCRT_*" } |
        Sort-Object LastWriteTime -Descending

    foreach ($package in $packages) {
        $candidate = Join-Path $package.FullName "mingw64\bin\g++.exe"
        if (Test-Path $candidate) {
            return $candidate
        }
    }

    return $null
}

Write-Host "=== Lesson 12 C++ environment setup ===" -ForegroundColor Cyan
$gpp = Find-Gpp

if ($null -eq $gpp) {
    $winget = Get-Command winget.exe -ErrorAction SilentlyContinue
    if ($null -eq $winget) {
        throw "Neither g++ nor winget was found. Install App Installer from Microsoft Store, then rerun this script."
    }

    Write-Host "g++ was not found. Installing WinLibs MinGW-w64 with winget..." -ForegroundColor Yellow
    & $winget.Source install --id BrechtSanders.WinLibs.POSIX.UCRT --exact --source winget --accept-package-agreements --accept-source-agreements
    if ($LASTEXITCODE -ne 0) {
        throw "winget installation failed with exit code $LASTEXITCODE."
    }

    $gpp = Find-Gpp
    if ($null -eq $gpp) {
        throw "WinLibs was installed, but g++.exe could not be located under the winget package directory."
    }
}

$compilerBin = Split-Path -Parent $gpp
$userPath = [Environment]::GetEnvironmentVariable("Path", "User")
$pathEntries = @($userPath -split ";" | Where-Object { -not [string]::IsNullOrWhiteSpace($_) })
$alreadyInPath = $false
foreach ($entry in $pathEntries) {
    if ($entry.TrimEnd("\") -ieq $compilerBin.TrimEnd("\")) {
        $alreadyInPath = $true
        break
    }
}

if (-not $alreadyInPath) {
    $newUserPath = if ([string]::IsNullOrWhiteSpace($userPath)) {
        $compilerBin
    }
    else {
        "$userPath;$compilerBin"
    }
    [Environment]::SetEnvironmentVariable("Path", $newUserPath, "User")
    Write-Host "Added compiler directory to the user PATH." -ForegroundColor Green
}
else {
    Write-Host "Compiler directory is already present in the user PATH." -ForegroundColor DarkGreen
}

if (-not (($env:Path -split ";") | Where-Object { $_.TrimEnd("\") -ieq $compilerBin.TrimEnd("\") })) {
    $env:Path = "$compilerBin;$env:Path"
}

Write-Host "Compiler: $gpp"
$versionLine = (& $gpp --version | Select-Object -First 1)
if ($LASTEXITCODE -ne 0) {
    throw "g++ --version failed with exit code $LASTEXITCODE."
}
Write-Host "Version:  $versionLine"

$tempDir = Join-Path ([IO.Path]::GetTempPath()) ("lesson12-cpp-smoke-" + [Guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Path $tempDir | Out-Null
try {
    $sourcePath = Join-Path $tempDir "smoke.cpp"
    $exePath = Join-Path $tempDir "smoke.exe"
    $source = @"
#include <iostream>
int main() { std::cout << "compiler-ready"; }
"@
    [IO.File]::WriteAllText($sourcePath, $source, [Text.UTF8Encoding]::new($false))

    & $gpp -std=c++17 -Wall -Wextra -pedantic $sourcePath -o $exePath
    if ($LASTEXITCODE -ne 0) {
        throw "The compiler smoke test did not compile."
    }

    $smokeOutput = (& $exePath | Out-String).Trim()
    if ($LASTEXITCODE -ne 0 -or $smokeOutput -ne "compiler-ready") {
        throw "The compiled smoke test did not run correctly. Output: $smokeOutput"
    }

    Write-Host "[PASS] g++ compiled and ran a C++17 program successfully." -ForegroundColor Green
}
finally {
    Remove-Item -LiteralPath $tempDir -Recurse -Force -ErrorAction SilentlyContinue
}

Write-Host "Environment setup is complete. New terminals can use g++ directly." -ForegroundColor Cyan
