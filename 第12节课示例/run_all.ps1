param(
    [switch]$ShowCompilerErrors
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"
[Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
$OutputEncoding = [Text.UTF8Encoding]::new($false)
& chcp.com 65001 | Out-Null

$Root = Split-Path -Parent $MyInvocation.MyCommand.Path
$BuildRoot = Join-Path $Root "build\lesson12"
New-Item -ItemType Directory -Path $BuildRoot -Force | Out-Null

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
    if (Test-Path $packageRoot) {
        $packages = Get-ChildItem -Path $packageRoot -Directory -ErrorAction SilentlyContinue |
            Where-Object { $_.Name -like "BrechtSanders.WinLibs.POSIX.UCRT_*" } |
            Sort-Object LastWriteTime -Descending
        foreach ($package in $packages) {
            $candidate = Join-Path $package.FullName "mingw64\bin\g++.exe"
            if (Test-Path $candidate) {
                return $candidate
            }
        }
    }

    return $null
}

$Gpp = Find-Gpp
if ($null -eq $Gpp) {
    throw "g++ was not found. Run .\00_env\setup_env.ps1 first."
}

function Invoke-Demo {
    param(
        [Parameter(Mandatory = $true)][string]$Number,
        [Parameter(Mandatory = $true)][string]$Title,
        [Parameter(Mandatory = $true)][string]$RelativeSource,
        [Parameter(Mandatory = $true)][string]$OutputName
    )

    $source = Join-Path $Root $RelativeSource
    $exe = Join-Path $BuildRoot ($OutputName + ".exe")

    Write-Host ""
    Write-Host "[$Number] $Title" -ForegroundColor Cyan
    Write-Host "    compile: $RelativeSource"
    & $Gpp -std=c++17 -Wall -Wextra -pedantic $source -o $exe
    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $RelativeSource"
    }

    Write-Host "    run:" -ForegroundColor DarkGray
    & $exe
    if ($LASTEXITCODE -ne 0) {
        throw "Program exited with code ${LASTEXITCODE}: $OutputName.exe"
    }
    Write-Host "    [PASS]" -ForegroundColor Green
}

function Assert-CompileFails {
    param(
        [Parameter(Mandatory = $true)][string]$Label,
        [Parameter(Mandatory = $true)][string]$RelativeSource,
        [Parameter(Mandatory = $true)][string]$ExpectedText
    )

    $source = Join-Path $Root $RelativeSource
    $object = Join-Path $BuildRoot (([IO.Path]::GetFileNameWithoutExtension($RelativeSource)) + ".o")
    $oldPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        $diagnostics = @(& $Gpp -std=c++17 -Wall -Wextra -pedantic -c $source -o $object 2>&1)
        $exitCode = $LASTEXITCODE
    }
    finally {
        $ErrorActionPreference = $oldPreference
    }

    if ($exitCode -eq 0) {
        throw "Expected compilation to fail, but it succeeded: $RelativeSource"
    }

    $diagnosticText = $diagnostics | Out-String
    if ($diagnosticText -notmatch [Regex]::Escape($ExpectedText)) {
        throw "Compilation failed as expected, but the diagnostic did not contain '$ExpectedText': $RelativeSource"
    }

    Write-Host "    [PASS] $Label -> expected compiler error contains '$ExpectedText'" -ForegroundColor Green
    if ($ShowCompilerErrors) {
        $diagnostics | ForEach-Object { Write-Host "    $_" -ForegroundColor DarkGray }
    }
}

Write-Host "=============================================================="
Write-Host " Lesson 12: inheritance core + polymorphism teaser"
Write-Host " Compiler: $Gpp"
Write-Host "=============================================================="

Invoke-Demo "1.1" "组合：生日是人的一部分" "01_composition_inherit\composition.cpp" "composition"
Invoke-Demo "1.2" "继承：学生是人的一种" "01_composition_inherit\inheritance.cpp" "inheritance"
Invoke-Demo "2.1" "公有继承与访问限定" "02_access_control\public_inherit.cpp" "public_inherit"
Invoke-Demo "2.2" "观察当前编译器的对象布局" "02_access_control\memory_layout.cpp" "memory_layout"
Invoke-Demo "2.3" "三种继承方式的编译期证明" "02_access_control\three_ways.cpp" "three_ways"

Write-Host ""
Write-Host "[2.4] 故意写错：确认访问控制真的会拦截" -ForegroundColor Cyan
Assert-CompileFails "派生类不能访问基类 private" "02_access_control\error_base_private.cpp" "is private within this context"
Assert-CompileFails "外部不能访问 protected" "02_access_control\error_outer_access.cpp" "is protected within this context"

Invoke-Demo "3.1" "构造与析构顺序" "03_ctor_dtor\ctor_dtor.cpp" "ctor_dtor"

Write-Host ""
Write-Host "[3.2] 故意写错：确认基类必须自己构造自己的成员" -ForegroundColor Cyan
Assert-CompileFails "派生类不能直接初始化基类成员" "03_ctor_dtor\error_init_base_member.cpp" "does not have any field named"
Assert-CompileFails "缺少基类默认构造函数" "03_ctor_dtor\error_no_default_ctor.cpp" "no matching function for call"

Invoke-Demo "4" "选讲彩蛋：动物园程序员面试（运行时多态）" "04_polymorphism_teaser\polymorphism_teaser.cpp" "polymorphism_teaser"

Write-Host ""
Write-Host "=============================================================="
Write-Host " [PASS] All runnable examples compiled and ran successfully."
Write-Host " [PASS] All four intentional-error examples failed as expected."
Write-Host "==============================================================" -ForegroundColor Green
