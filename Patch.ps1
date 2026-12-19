# 制作：ChatGPT（Codex）｜任务：Inside the Backrooms 简中补译与校订
#Requires -Version 5.1
param(
    [ValidateSet('Install','Restore','Validate')][string]$Action = 'Validate',
    [string]$GameDir = ''
)
$ErrorActionPreference = 'Stop'
$original = '9264346e585003160c62e82124283807f9cbf63672879af576c977f6c5e629b5'
$patched  = '098c08b175c43aee7db279cc5b144bb5efbff921ea76f450cf3127eaba291805'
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
    if ($dict.Count -ne 106) { throw '补丁词条数不符，请重新下载完整压缩包。' }
    $rx = [regex]'(?s)<([A-Za-z0-9_]+)>(.*?)</\1>'
    $text = $rx.Replace($text, [Text.RegularExpressions.MatchEvaluator]{ param($m)
        $key = $m.Groups[1].Value
        if (!$dict.ContainsKey($key)) { return $m.Value }
        $value = $dict[$key].Replace('&','&amp;').Replace('<','&lt;').Replace('>','&gt;')
        return "<$key>$value</$key>"
    })
    foreach ($key in @('brightness_info','vsync','fov')) {
        $text = $text.Replace('</Language>',"  <$key>" + [Security.SecurityElement]::Escape($dict[$key]) + "</$key>`r`n</Language>")
    }
    $out = $utf8.GetBytes($text)
    if ((Hash-Bytes $out) -ne $patched) { throw '生成结果校验失败，未写入。请检查补丁文件是否完整。' }
    return ,$out
}
# 制作：ChatGPT（Codex）｜任务：支持语言表和菜单资源的校验、升级与还原
function Write-Data($path,[byte[]]$bytes) {
    $tmp = $path + '.ITBZ-' + [guid]::NewGuid().ToString('N') + '.tmp'
    try {
        [IO.File]::WriteAllBytes($tmp,$bytes)
        if ((Hash-File $tmp) -ne (Hash-Bytes $bytes)) { throw '临时文件校验失败' }
        if ([IO.File]::Exists($path)) { [IO.File]::Replace($tmp,$path,[NullString]::Value) }
        else { [IO.File]::Move($tmp,$path) }
    } finally { if ([IO.File]::Exists($tmp)) { [IO.File]::Delete($tmp) } }
}
function File-State($path) {
    if ([IO.Directory]::Exists($path)) { throw "路径被占用：$path" }
    if (![IO.File]::Exists($path)) { return 'absent' }
    return Hash-File $path
}
function Change($path,$before,$after) {
    if ((File-State $path) -ne $before) { throw "文件已变化：$path" }
    if ($after -eq 'absent') {
        if ($path -ne $dllPath -or $before -notin $dllHashes) { throw '不删除未识别的文件。' }
        [IO.File]::Delete($path)
    } else { Write-Data $path $pool[$after] }
}
try {
    Write-Host 'Inside the Backrooms | 简中补充包 v1.2.1 | Steam 27432716 | Windows x64'
    if (!$GameDir) { $GameDir = Find-Game }
    if ([string]::IsNullOrWhiteSpace($GameDir)) { throw '未选择目录。' }
    $rootDir = (Get-Item -LiteralPath $GameDir).FullName
    $data = Join-Path $rootDir 'Inside the Backrooms_Data'
    $saves = Join-Path $rootDir 'ITBZ-backup-27432716'
    $dllPath = Join-Path $data 'Plugins\x86_64\ITBZ.dll'
    $dllHash = '088f7ca1197476ae80f3ae1ae2c43e553c804bf7c15cd411752415d08561dd58'
    $dllHashes = @($dllHash,'d48a0ece4559ab26322b8f1bd8eeba0b24db3679692e0845a400d4244e997cce','7eafdb43f42c1beb0d420ef20dad002ab299a7c508fa398dff7de9ae0e0e1106','549131f95b7be174d685aaf877cc8983c20a178241ab9e7db9ea807ec04f27b3','8887b95e86d967ab8d6dced9dfd78e52511c4c1488b6dd2e2d68c276b9c17986')
    $oldXml = 'ab29d29a670c6e871d7a32329f052f6dda83525f8b254d8650c9be1c8228a33d'
    $pool = @{}; $parts = @(
        @{path=$dllPath;src='absent';dst=$dllHash;allowed=$dllHashes},
        @{path=(Join-Path $rootDir $relative);bak=(Join-Path $rootDir 'ITB-Chinese-27432716.original.bak');src=$original;dst=$patched;allowed=@($oldXml)},
        @{path=(Join-Path $data 'level0');bak=(Join-Path $saves 'level0');src='585781e6f04b39cab080114cf4be7ba996a1c3aeef85f1e3b9791f0f3c1725c5';dst='9bd59b20ef3cfcfdb3cbde86b8bb1d2fc68ff7fca6073b9598dd6015c5a09c4e';allowed=@('e4765802235313aae010ac4b45a619ad4c0e59bc321662f72e2a6264554242f1')},
        @{path=(Join-Path $data 'globalgamemanagers');bak=(Join-Path $saves 'globalgamemanagers');src='ab5f692c3b55f90496b2bd1efa513ac203e532f59ae69fcc75a3b1406cb0918c';dst='1a48470c7635536128ed01baacf878518a5b84eba85d73e8f88aba18eff60cb4';allowed=@()},
        @{path=(Join-Path $data 'level1');bak=(Join-Path $saves 'level1');src='7d57d077077fb8b65ac5b4c514b2cd3bb5b031b2882dd3cf2887e3592068b932';dst='7b490e60f9819548542be2ad9a7562a744af8bf819d4e5de49b357e54c275a36';allowed=@();hudOffsets=@(1295424,1290040)},
        @{path=(Join-Path $data 'level3');bak=(Join-Path $saves 'level3');src='2097280dd93e7581f8f391bb5f942e6859acde661c031220c0e82dddde6c1ec6';dst='b0e2634c082a9bf846639198ff84fbfed0623e7743a09c566aca66c111329903';allowed=@();hudOffsets=@(1265904,1240568)},
        @{path=(Join-Path $data 'level4');bak=(Join-Path $saves 'level4');src='0eb881b5940f5a61af74472bd2d692a4eba8b692bec534b91a6955817a466729';dst='bfbcfd201a473c1a8fa85ea50f53bc3e67902efd1ea7f8288ce9f0eb66a6394d';allowed=@();hudOffsets=@(694864,669528)}
    )
    Write-Host "游戏目录：$rootDir"
    if (![IO.Directory]::Exists([IO.Path]::GetDirectoryName($dllPath))) { throw '找不到 x64 插件目录。' }
    foreach ($part in $parts) {
        $h = File-State $part.path; $part.current = $h
        if ($h -ne $part.src -and $h -ne $part.dst -and $h -notin $part.allowed) { throw "文件版本不符，拒绝覆盖：$($part.path)" }
        if ($h -ne 'absent') { $pool[$h] = [IO.File]::ReadAllBytes($part.path) }
        if ($part.bak) {
            $bh = File-State $part.bak
            if ($bh -eq $part.src) { $pool[$bh] = [IO.File]::ReadAllBytes($part.bak) }
            elseif ($bh -ne 'absent' -or $h -ne $part.src) { throw "备份缺失或不匹配：$($part.bak)" }
            if ((Hash-Bytes $pool[$part.src]) -ne $part.src) { throw '原始资源已变化。' }
        }
        $part.goal = if ($Action -eq 'Restore') { $part.src } else { $part.dst }
    }
    if ($Action -ne 'Restore') {
        $pool[$dllHash] = [IO.File]::ReadAllBytes((Join-Path $PSScriptRoot 'ITBZ.dll'))
        $pool[$patched] = Make-Patch $pool[$original]
        $scene = $pool[$parts[2].src].Clone()
        # Save Info 和 Status：只修改内置中文字体、配套材质的 pathID。
        foreach ($at in @(1538872,1527020)) {
            [BitConverter]::GetBytes([int64]14453).CopyTo($scene,$at+4)
            [BitConverter]::GetBytes([int64]396).CopyTo($scene,$at+16)
        }
        $pool[$parts[2].dst] = $scene
        # BuildSettings.preloadedPlugins：使用紧随对象后的 12 字节空隙，不改其它对象偏移。
        $ggm = $pool[$parts[3].src].Clone()
        [Array]::Copy($ggm,289680,$ggm,289692,132)
        [BitConverter]::GetBytes([int]2960).CopyTo($ggm,812)
        [BitConverter]::GetBytes([int]1).CopyTo($ggm,289676)
        [BitConverter]::GetBytes([int]8).CopyTo($ggm,289680)
        [Text.Encoding]::ASCII.GetBytes('ITBZ.dll').CopyTo($ggm,289684)
        $pool[$parts[3].dst] = $ggm
        # PlayersLobby / CustomModdedScene / GameCore 各有一份 PuzzleHintText 和 Close。
        # 只换字体及材质的 pathID，保留各场景指向 sharedassets0 的 fileID (3 / 2 / 2)。
        foreach ($part in $parts) {
            if (!$part.hudOffsets) { continue }
            $hud = $pool[$part.src].Clone()
            foreach ($at in $part.hudOffsets) {
                [BitConverter]::GetBytes([int64]14453).CopyTo($hud,$at+4)
                [BitConverter]::GetBytes([int64]396).CopyTo($hud,$at+16)
            }
            $pool[$part.dst] = $hud
        }
        foreach ($part in $parts) { if ((Hash-Bytes $pool[$part.dst]) -ne $part.dst) { throw "生成校验不符：$($part.path)" } }
    }
    # Migration from the separate local tool: do not overwrite unrelated level files.
    if ($Action -ne 'Restore' -and [IO.Directory]::Exists((Join-Path $rootDir 'ITB-Level6-backup-27432716'))) {
        if ((File-State (Join-Path $data 'level37')) -ne '701dd3561010c0001a842940ac3f6f5b794682f38ecaf435bf653cbc0041c4dc' -or
            (File-State (Join-Path $data 'sharedassets37.assets')) -ne 'f88c141bfdd249f830804e26e35efa96226af4d59636af6d159db00a38b45e44') {
            throw '检测到 Level 6 离线调光资源尚未还原。请先用独立调光器恢复本关原版，再使用内置工具箱。'
        }
    }
    $pending = @($parts | Where-Object { $_.current -ne $_.goal })
    if ($Action -eq 'Validate') {
        if (!$pending.Count) { Write-Host '已安装 v1.2.1，插件、六份资源和备份校验通过。' }
        else { Write-Host '当前不是完整 v1.2.1；补丁可安装或升级。只读校验通过。' }
        exit 0
    }
    if (!$pending.Count) { Write-Host '文件已是目标版本，无需重复操作。'; exit 0 }
    if (Get-Process 'Inside the Backrooms' -ErrorAction SilentlyContinue) { throw '请先退出游戏。' }
    if ($Action -eq 'Install') {
        $null = [IO.Directory]::CreateDirectory($saves)
        foreach ($part in $parts) {
            if (!$part.bak) { continue }
            if (![IO.File]::Exists($part.bak)) { [IO.File]::Copy($part.path,$part.bak,$false) }
            if ((File-State $part.bak) -ne $part.src) { throw "备份失败：$($part.bak)" }
        }
    } else { [Array]::Reverse($pending) }
    $done = [Collections.Stack]::new()
    try {
        foreach ($part in $pending) {
            Change $part.path $part.current $part.goal
            $done.Push($part)
            if ((File-State $part.path) -ne $part.goal) { throw "写入校验失败：$($part.path)" }
        }
    } catch {
        $reason = $_.Exception.Message
        while ($done.Count) {
            $part = $done.Pop()
            try { Change $part.path $part.goal $part.current } catch { Write-Warning "自动回退失败：$($part.path)，请保留备份。" }
        }
        throw $reason
    }
    if ($Action -eq 'Restore') { Write-Host '已还原原版，备份保留在游戏目录。' }
    else { Write-Host '安装成功！中文补丁已就绪。按 Ins 打开或收起工具箱，用鼠标开关、调节画面。默认关闭。' }
} catch { Write-Host ('操作未完成：' + $_.Exception.Message) -ForegroundColor Red; exit 1 }
