#Requires -Version 5.1
<#
.SYNOPSIS
  用标准 Windows 托管 runner 上的 MSVC 编译正式工程 Release|x64。

.DESCRIPTION
  成功标准只有编译：海中鱼巣.vcxproj / PlatformToolset v145 / Release|x64，
  并确认 PostBuild 把初始化材料和词典放到了 exe 旁边。
  不启动正式入口，不调用 HTTP 冒烟。当前 main 的会话旁路仍是窄字符 ofstream
  加 UTF-8 中文路径，en-US runner 写不出 D:\TEMP\海中鱼巣\last-session-url.txt；
  对应宽路径修复不在 main 上，因此不能只靠 CI 文件把冒烟跑通。
  OutDir / IntDir 放在 RUNNER_TEMP，不改产品里的默认输出目录。
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $false)]
    [string]$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path,

    [Parameter(Mandatory = $false)]
    [string]$Configuration = 'Release',

    [Parameter(Mandatory = $false)]
    [string]$Platform = 'x64',

    [Parameter(Mandatory = $false)]
    [string]$ArtifactRoot
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
if (Get-Variable -Name PSNativeCommandUseErrorActionPreference -ErrorAction SilentlyContinue) {
    $PSNativeCommandUseErrorActionPreference = $false
}

function Write-Step([string]$Message) {
    Write-Host ""
    Write-Host ("==== {0} ====" -f $Message) -ForegroundColor Cyan
}

function New-Directory([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path)) {
        New-Item -ItemType Directory -Path $Path -Force | Out-Null
    }
    return (Resolve-Path -LiteralPath $Path).Path
}

function Add-TrailingSlash([string]$Path) {
    if ($Path.EndsWith('\') -or $Path.EndsWith('/')) { return $Path }
    return ($Path + '\')
}

function Get-VsInstallPath {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path -LiteralPath $vswhere)) {
        throw "vswhere.exe 不存在: $vswhere。windows-latest 上没有 Visual Studio Installer，不能改用付费或自定义 runner。"
    }
    $installPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if ($LASTEXITCODE -ne 0) {
        throw "vswhere 失败: $LASTEXITCODE"
    }
    $text = [string]($installPath | Where-Object { -not [string]::IsNullOrWhiteSpace($_) } | Select-Object -First 1)
    if ([string]::IsNullOrWhiteSpace($text)) {
        throw 'vswhere 未找到带 VC Tools x86/x64 的 Visual Studio。windows-latest 缺少编译所需组件；不会改用付费或自定义 runner。'
    }
    return $text.Trim()
}

function Get-V145ToolsetProps([string]$InstallPath) {
    $root = Join-Path $InstallPath 'MSBuild\Microsoft\VC'
    if (-not (Test-Path -LiteralPath $root)) {
        return $null
    }
    $hit = Get-ChildItem -LiteralPath $root -Recurse -Filter 'Toolset.props' -ErrorAction SilentlyContinue |
        Where-Object { $_.Directory.Name -eq 'v145' } |
        Select-Object -First 1
    if ($null -eq $hit) { return $null }
    return $hit.FullName
}

$baseTemp = if ($env:RUNNER_TEMP) { $env:RUNNER_TEMP } else { $env:TEMP }
if (-not $ArtifactRoot) {
    $ArtifactRoot = Join-Path $baseTemp 'hy-ego-msvc-compile\artifacts'
}
$ArtifactRoot = New-Directory $ArtifactRoot
$summaryPath = Join-Path $ArtifactRoot 'compile-summary.txt'
$msbuildLog = Join-Path $ArtifactRoot 'msbuild.log'

$RepoRoot = (Resolve-Path -LiteralPath $RepoRoot).Path
$buildRoot = Join-Path $baseTemp 'HY-Ego-build-Release'
$outDir = Add-TrailingSlash (Join-Path $buildRoot 'bin')
$intDir = Add-TrailingSlash (Join-Path $buildRoot 'obj')
New-Directory $outDir | Out-Null
New-Directory $intDir | Out-Null

$summary = [ordered]@{
    result = 'failed'
    configuration = $Configuration
    platform = $Platform
    repoRoot = $RepoRoot
    outDir = $outDir
    intDir = $intDir
    msbuildLog = $msbuildLog
    vsInstall = ''
    toolsetProps = ''
    msbuild = ''
    exe = ''
    msbuildExit = ''
    error = ''
}

function Write-Summary {
    $lines = foreach ($key in $summary.Keys) {
        '{0}={1}' -f $key, $summary[$key]
    }
    $lines | Set-Content -LiteralPath $summaryPath -Encoding utf8
    Write-Host ($lines -join "`n")
}

try {
    Write-Step 'Locate VS 2026 / PlatformToolset v145'
    $install = Get-VsInstallPath
    $summary.vsInstall = $install
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $display = & $vswhere -latest -products * -property catalog_productDisplayVersion
    Write-Host ("installationPath={0}" -f $install)
    Write-Host ("catalog_productDisplayVersion={0}" -f (($display | Select-Object -First 1)))

    $toolsetProps = Get-V145ToolsetProps $install
    if (-not $toolsetProps) {
        throw "windows-latest 的 Visual Studio 安装里没有 PlatformToolset v145（工程 海中鱼巣.vcxproj 要求 v145 / VS 2026）。不会改用付费、更大或自定义 runner。安装路径: $install"
    }
    $summary.toolsetProps = $toolsetProps
    Write-Host ("v145 Toolset.props={0}" -f $toolsetProps)

    $msbuild = Join-Path $install 'MSBuild\Current\Bin\MSBuild.exe'
    if (-not (Test-Path -LiteralPath $msbuild)) {
        throw "MSBuild.exe 不存在: $msbuild"
    }
    $summary.msbuild = $msbuild

    $project = Join-Path $RepoRoot '海中鱼巣.vcxproj'
    if (-not (Test-Path -LiteralPath $project)) {
        throw "找不到工程文件: $project"
    }

    Write-Step 'MSBuild Release|x64'
    Write-Host ("msbuild {0} /p:Configuration={1} /p:Platform={2}" -f $project, $Configuration, $Platform)
    # EnableD455RealSense 默认 false，不需要 vcpkg。
    & $msbuild $project `
        /t:Build /m `
        "/p:Configuration=$Configuration" `
        "/p:Platform=$Platform" `
        "/p:OutDir=$outDir" `
        "/p:IntDir=$intDir" `
        /nologo /v:minimal `
        /fl "/flp:LogFile=$msbuildLog;Verbosity=normal"
    $summary.msbuildExit = [string]$LASTEXITCODE
    if ($LASTEXITCODE -ne 0) {
        throw "msbuild failed: $LASTEXITCODE (log=$msbuildLog)"
    }

    $exe = Join-Path $outDir '海中鱼巣.exe'
    $summary.exe = $exe
    if (-not (Test-Path -LiteralPath $exe)) {
        throw "missing exe: $exe"
    }
    foreach ($rel in @('初始化材料', '基础数据\词典')) {
        $path = Join-Path $outDir $rel
        if (-not (Test-Path -LiteralPath $path)) {
            throw "PostBuild data missing next to exe: $path"
        }
        Write-Host "OK: $path"
    }
    Get-Item -LiteralPath $exe | Format-List FullName, Length, LastWriteTime
    $summary.result = 'succeeded'
}
catch {
    $summary.error = $_.Exception.Message
    Write-Host $summary.error -ForegroundColor Red
    Write-Summary
    throw
}

Write-Summary
Write-Host 'MSVC Release|x64 compile succeeded.' -ForegroundColor Green
