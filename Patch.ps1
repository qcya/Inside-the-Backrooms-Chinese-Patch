# 制作：ChatGPT（Codex）｜任务：Inside the Backrooms 简中补译与校订
#Requires -Version 5.1
param(
    [ValidateSet('Install','Restore','Validate')][string]$Action = 'Validate',
    [string]$GameDir = ''
)
$ErrorActionPreference = 'Stop'
$original = '9264346e585003160c62e82124283807f9cbf63672879af576c977f6c5e629b5'
$patched  = 'ab29d29a670c6e871d7a32329f052f6dda83525f8b254d8650c9be1c8228a33d'
$relative = 'Inside the Backrooms_Data\StreamingAssets\Languages\Chinese.xml'
$utf8 = [Text.UTF8Encoding]::new($true, $true)
function Hash-Bytes([byte[]]$Data) {
    $sha = [Security.Cryptography.SHA256]::Create()
    try { return [BitConverter]::ToString($sha.ComputeHash($Data)).Replace('-','').ToLowerInvariant() }
    finally { $sha.Dispose() }
}
function Hash-File($Path) { return Hash-Bytes ([IO.File]::ReadAllBytes($Path)) }
function Find-Game {
    $dirs = @($PSScriptRoot, [IO.Path]::GetDirectoryName($PSScriptRoot))
    $steam = @((Get-ItemProperty 'HKCU:\Software\Valve\Steam' -ErrorAction SilentlyContinue).SteamPath,
        (Get-ItemProperty 'HKLM:\SOFTWARE\WOW6432Node\Valve\Steam' -ErrorAction SilentlyContinue).InstallPath,
        "${env:ProgramFiles(x86)}\Steam")
    foreach ($root in ($steam | Where-Object { $_ } | Select-Object -Unique)) {
        $libs = @($root)
        $vdf = [IO.Path]::Combine($root,'steamapps','libraryfolders.vdf')
        if ([IO.File]::Exists($vdf)) {
            foreach ($line in [IO.File]::ReadLines($vdf)) {
                if ($line -match '^\s*"path"\s+"([^"]+)"') { $libs += $Matches[1].Replace('\\','\') }
            }
        }
        foreach ($lib in $libs) { $dirs += [IO.Path]::Combine($lib,'steamapps','common','Inside the Backrooms') }
    }
    $found = @($dirs | Where-Object { $_ -and [IO.File]::Exists([IO.Path]::Combine($_,$relative)) } | ForEach-Object { [IO.Path]::GetFullPath($_) } | Sort-Object -Unique)
    if ($found.Count -eq 1) { return $found[0] }
    if ($found.Count) { Write-Host ('检测到多个副本：' + ($found -join '；')) }
    return (Read-Host '请粘贴游戏根目录（包含 Inside the Backrooms.exe），回车确认').Trim().Trim('"')
}
function Make-Patch([byte[]]$Bytes) {
    $text = $utf8.GetString($Bytes) # 保留开头的 BOM，未命中的字符逐字节不变
    $json = [IO.File]::ReadAllText([IO.Path]::Combine($PSScriptRoot,'translations.json'),$utf8) | ConvertFrom-Json
    $dict = [Collections.Generic.Dictionary[string,string]]::new([StringComparer]::Ordinal)
    foreach ($entry in $json.PSObject.Properties) {
        if ($entry.Name -notmatch '^[a-zA-Z0-9_]+$' -or [string]::IsNullOrWhiteSpace($entry.Value)) { throw '词条无效。' }
        $dict.Add($entry.Name, $entry.Value.Replace("`r`n","`n").Replace("`n","`r`n"))
    }
    if ($dict.Count -ne 99) { throw '补丁词条数不符，请重新下载完整压缩包。' }
    $rx = [regex]'(?s)<([A-Za-z0-9_]+)>(.*?)</\1>'
    $text = $rx.Replace($text, [Text.RegularExpressions.MatchEvaluator]{ param($m)
        $key = $m.Groups[1].Value
        if (!$dict.ContainsKey($key)) { return $m.Value }
        $value = $dict[$key].Replace('&','&amp;').Replace('<','&lt;').Replace('>','&gt;')
        return "<$key>$value</$key>"
    })
    $out = $utf8.GetBytes($text)
    if ((Hash-Bytes $out) -ne $patched) { throw '生成结果校验失败，未写入。请检查补丁文件是否完整。' }
    return ,$out
}
try {
    Write-Host 'Inside the Backrooms | 简中修正补丁 v1.0.0 | Steam 27432716'
    if (!$GameDir) { $GameDir = Find-Game }
    if ([string]::IsNullOrWhiteSpace($GameDir)) { throw '未选择目录。' }
    $rootDir = (Get-Item -LiteralPath $GameDir).FullName
    $target = [IO.Path]::Combine($rootDir,$relative)
    $backup = [IO.Path]::Combine($rootDir,'ITB-Chinese-27432716.original.bak')
    if (![IO.File]::Exists($target)) { throw "未找到语言文件：$target" }
    Write-Host "目标：$target"
    $bytes = [IO.File]::ReadAllBytes($target)
    $current = Hash-Bytes $bytes
    if ($current -notin @($original,$patched)) { throw "语言文件不匹配，可能更新过或已装其他补丁。为保护现有内容，拒绝覆盖。SHA-256: $current" }
    $hasBackup = [IO.File]::Exists($backup)
    if ($hasBackup -and (Hash-File $backup) -ne $original) { throw "发现内容不符的同名备份，请先妥善保管：$backup" }
    if ($Action -eq 'Validate') {
        if ($current -eq $original) { $null = Make-Patch $bytes; Write-Host '原版匹配，补丁试生成通过。未写入游戏目录。' }
        else {
            if (!$hasBackup) { throw '补丁已生效，但原版备份缺失。请用 Steam 验证文件完整性恢复原版。' }
            $null = Make-Patch ([IO.File]::ReadAllBytes($backup)); Write-Host '补丁和原版备份均已通过校验。'
        }
        exit 0
    }
    if ($Action -eq 'Restore' -and $current -eq $original) { Write-Host '已是原版，无需还原。'; exit 0 }
    if ($Action -eq 'Install' -and $current -eq $patched) {
        if (!$hasBackup) { throw '已安装，但缺少备份。请用 Steam 验证文件完整性后再安装。' }
        Write-Host '已安装，不重复写入。'; exit 0
    }
    if (Get-Process -Name 'Inside the Backrooms' -ErrorAction SilentlyContinue) { throw '请退出游戏后重试。' }
    if ($Action -eq 'Restore') {
        if (!$hasBackup) { throw '备份缺失。请用 Steam 验证文件完整性恢复原版。' }
        if ((Hash-File $target) -ne $patched) { throw '检测到外部改动，已停止。' }
        [IO.File]::Replace($backup,$target,[NullString]::Value)
        if ((Hash-File $target) -ne $original) { throw '还原后校验失败，请使用 Steam 验证游戏文件完整性。' }
        Write-Host '已还原原版简中，SHA-256 校验通过。'; exit 0
    }
    $result = Make-Patch $bytes
    $tmp = [IO.Path]::Combine($rootDir, 'ITB-' + [Guid]::NewGuid().ToString('N') + '.tmp')
    $stream = [IO.File]::Open($tmp,'CreateNew','Write','None')
    try {
        try { $stream.Write($result,0,$result.Length); $stream.Flush($true) } finally { $stream.Dispose() }
        if ((Hash-File $tmp) -ne $patched -or (Hash-File $target) -ne $original) { throw '文件状态有变化，已停止。' }
        if (!$hasBackup) { [IO.File]::Copy($target,$backup,$false) }
        if ((Hash-File $backup) -ne $original) { throw '原版备份校验失败。' }
        [IO.File]::Replace($tmp,$target,[NullString]::Value)
    } finally { if ([IO.File]::Exists($tmp)) { [IO.File]::Delete($tmp) } }
    if ((Hash-File $target) -ne $patched) { throw "写入后校验失败，请保留备份：$backup" }
    Write-Host "安装成功！请在游戏中选择中文。`n原版备份：$backup"
} catch { Write-Host ('操作未完成：' + $_.Exception.Message) -ForegroundColor Red; exit 1 }
