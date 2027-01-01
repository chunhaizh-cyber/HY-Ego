#requires -Version 7.2
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

function 公开面检查 {
    $根 = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
    $编码 = [Text.UTF8Encoding]::new($false, $true)
    $合同 = Get-Content (Join-Path $PSScriptRoot '基础数据集.公开面.json') -Raw -Encoding utf8 | ConvertFrom-Json
    $工程 = [xml][IO.File]::ReadAllText((Join-Path $根 '海中鱼巣.vcxproj'), $编码)
    $文件 = @($工程.SelectNodes('//*[@Include]') | Where-Object { $_.LocalName -in 'ClInclude','ClCompile' } |
        ForEach-Object { $_.GetAttribute('Include').Replace('/','\') })
    $前缀 = '海中鱼巣\核心\新_基础数据集.'
    $规范 = Get-Content (Join-Path $根 '规范/4080_子规范_DATA-L1通用操作全集与冻结门禁.md') -Raw -Encoding utf8
    $表 = ($规范 -split '## 3\.')[1] -split '## 4\.' | Select-Object -First 1
    $入口 = @([regex]::Matches($表,'(?m)^\| ([一-龥]+) \|') | ForEach-Object { $_.Groups[1].Value } | Select-Object -Skip 1)
    if ($入口.Count -ne 9 -or ($入口 -join '/') -cne ($合同.入口 -join '/')) { throw '4080 表与清单不符' }
    foreach ($项 in $合同.声明摘要.PSObject.Properties) {
        $名 = $前缀 + $项.Name + '.h'
        if (@($文件 | Where-Object { $_ -ceq $名 }).Count -ne 1) { throw "声明登记异常 $名" }
        $文 = [IO.File]::ReadAllText((Join-Path $根 $名),$编码).Replace([string][char]13,'')
        $摘要 = [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($编码.GetBytes($文)))
        if ($摘要 -cne $项.Value) { throw "冻结声明变化 $名" }
        $净文 = ($文 -replace '(?m)//.*|(?m)^#.*','').Replace('结果状态','')
        if ($净文 -match $合同.禁用) { throw "越界标识 $名 $($Matches[0])" }
        if ($项.Name -eq '服务') {
            if ($文 -notmatch ('class ' + $合同.类 + ' final')) { throw '操作类不符' }
            foreach ($函数 in $入口) {
                $限定 = if ($合同.只读 -contains $函数) { 'const ' } else { '' }
                $签名 = "基础数据::$($函数)结果 $函数(const 基础数据::$($函数)请求& 输入) $($限定)noexcept;"
                if (-not $文.Contains($签名)) { throw "签名不符 $函数" }
            }
        } else {
            foreach ($值 in $合同.结论.PSObject.Properties) {
                if ($文 -notmatch ('(?m)^\s*'+$值.Name+' = '+$值.Value+',?$')) { throw "结论编号不符 $($值.Name)" }
            }
        }
    }
    # 稳定码是值类型，整个数据头仍按摘要冻结。另核公开签名和唯一实现。
    $码源 = $前缀 + '编码.cpp'
    if (@($文件 | Where-Object { $_ -ceq $码源 }).Count -ne 1) { throw '缺唯一编码实现' }
    $数据头 = [IO.File]::ReadAllText((Join-Path $根 ($前缀 + '数据.h')), $编码)
    $编码源 = [IO.File]::ReadAllText((Join-Path $根 $码源), $编码)
    if (($合同.稳定码值操作.名 -join '/') -cne '转十进制/解析十进制') { throw '稳定码值操作不符' }
    foreach ($项 in $合同.稳定码值操作) {
        $声明 = $项.声明
        if ([regex]::Matches($数据头, [regex]::Escape($声明)).Count -ne 1) { throw "稳定码声明不符 $声明" }
        $定义 = $声明.Replace('[[nodiscard]] ', '').Replace('static ', '').Replace(' = SIZE_MAX', '').TrimEnd(';')
        $定义 = $定义.Replace("> $($项.名)(", "> 稳定码::$($项.名)(")
        $式 = '(?m)^' + [regex]::Escape($定义) + '\s*\{'
        if ([regex]::Matches($编码源, $式).Count -ne 1) { throw "稳定码定义不符 $定义" }
    }
    $实现 = $前缀 + '服务.cpp'
    if (@($文件 | Where-Object { $_ -ceq $实现 }).Count -ne 1) { throw '缺唯一公开实现' }
    $正文 = [IO.File]::ReadAllText((Join-Path $根 $实现),$编码)
    foreach ($函数 in $入口) {
        $限定 = if ($合同.只读 -contains $函数) { 'const ' } else { '' }
        $定义 = "$($函数)结果 $($合同.类)::$函数(const $($函数)请求&"
        $式 = '(?m)^' + [regex]::Escape($定义) + '(\s+输入)?\) ' + $限定 + 'noexcept\s*\{'
        if ([regex]::Matches($正文, $式).Count -ne 1) { throw "公开实现与合同不符 $函数" }
    }
    foreach ($名 in $文件) {
        if ($名 -like '*基础数据集.验证*') { throw '验证目标混入主工程' }
        $路径 = Join-Path $根 $名
        $文 = [IO.File]::ReadAllText($路径,$编码)
        if ($名.StartsWith($前缀)) {
            # 仅 C 的完整、受宏控制的单处诊断依赖。其余文本仍逐行接受原约束。
            $例外 = '(?m)^#ifdef HY_EGO_DEBUG_LOG_L1_COST\r?\n#include "日志系统\.h"\r?\n#endif\r?$'
            if ($名 -ceq $实现) {
                if ([regex]::Matches($文,$例外).Count -ne 1 -or
                    $文件 -cnotcontains '海中鱼巣\核心\日志系统.h' -or
                    $文件 -cnotcontains '海中鱼巣\核心\开关.调试切片.h') { throw '隔离观测依赖不符' }
                $文 = [regex]::Replace($文,$例外,'')
            }
            if ($文 -match '(?m)^\s*#\s*include\s*[<"][^>"\r\n]*(日志系统|开关\.调试切片)\.h[>"]') { throw "诊断依赖越界 $名" }
            if ($文 -match '(?m)^\s*#\s*include\s*"(?!新_基础数据集\.[^"/\\]+\.h")' -or
                $文 -match '(?<!新_)\b基础数据集(::|\s+[一-龥])|CppUnitTest|TEST_METHOD') { throw "越界依赖 $名" }
            foreach ($引 in [regex]::Matches($文, '(?m)^\s*#\s*include\s*"([^"]+)"')) {
                $引用 = '海中鱼巣\核心\' + $引.Groups[1].Value
                if ($文件 -cnotcontains $引用) { throw "引用未纳入检查 $引用" }
            }
            if ($名.EndsWith('.h') -and $名 -cne ($前缀 + '数据.h') -and
                $文件 -cnotcontains ([IO.Path]::ChangeExtension($名,'cpp'))) { throw "缺配对实现 $名" }
            if ($名.EndsWith('.cpp') -and $文件 -notcontains ([IO.Path]::ChangeExtension($名,'h'))) { throw "缺配对头 $名" }
        } elseif ($文 -match '(?m)^\s*#\s*include\s*[<"][^">]*新_基础数据集\.(?!服务\.h)' -or
                  $文 -match '基础数据::(编码器|发布器|页树|存储器|介质)') { throw "绕过公开面 $名" }
    }
    "4080 公开面已核，入口 $($入口.Count)，稳定码值操作 $($合同.稳定码值操作.Count)，结论 $(@($合同.结论.PSObject.Properties).Count)，主工程文件 $($文件.Count)"
}
公开面检查
