# 深入后室 · Inside the Backrooms 简中补充包

**[下载 Windows x64 补丁](https://github.com/qcya/Inside-the-Backrooms-Chinese-Patch/releases/latest/download/ITB-ZH-CN-Windows.zip)** · [版本记录](https://github.com/qcya/Inside-the-Backrooms-Chinese-Patch/releases) · [反馈问题](https://github.com/qcya/Inside-the-Backrooms-Chinese-Patch/issues)

这是基于游戏自带中文的非官方补充包，适用于 [Steam](https://store.steampowered.com/app/1987080/) Windows x64 Build **27432716**。v1.1.0 已包含之前的语言表修正，**不用先装旧版**。

## 安装与还原

1. 退出游戏。下载上方 ZIP 并**完整解压**。不要直接从压缩包内运行。
2. 双击 `Install.cmd`。安装器会查找 Steam 游戏库，也可以把包含 `Inside the Backrooms.exe` 的游戏目录拖到脚本上。
3. 启动游戏，在设置中选择中文。检查开场“按任意键开始游戏”、新游戏中的“房间名称”和“默认生成点”。刚切换语言时建议重启一次。

| 入口 | 作用 |
|---|---|
| `Validate.cmd` | 只读检查当前状态、备份、生成结果和插件版本 |
| `Install.cmd` | 安装或从 v1.0.0 升级；已安装时不重复叠加 |
| `Restore.cmd` | 退回原版语言表与菜单资源，移除本补丁的插件；原版备份保留 |

使用 Windows 自带的 PowerShell 5.1，无需 Python、模组加载器或另装字体。**本版包含本地原生 Unity 插件 `ITBZ.dll`**，不是纯 XML 包。安装器不联网，不改游戏 EXE、存档、屏幕设置或其他语言文件。请使用完整的同版安装包还原，不要只删 DLL 或只换回语言表。

## 改了哪些地方

- 开场、亮度说明、垂直同步、视野和常用图形选项；工坊搜索、分类、排序和部分上传界面。
- 建房界面、关卡纪录、实体名称和生成点；给房主存档说明和联机搜索状态换用游戏内置的中文字体和材质。
- 纸条、道具用途、录像字幕、解谜条件和房主提示。原表 760 个节点中修改 103 个、保留 657 个，新增 3 个键。详见[修正清单](CHANGES.md)和[校订笔记](LOCALIZATION.md)（含谜题提示）。

本地插件预处理菜单，后续刷新动态生成的显示文字，个别选项切换时仍可能短暂出现英文。作者上传的地图标题、介绍、玩家输入内容、Logo 和场景贴图不在翻译范围内。未逐关验收所有界面，也未测试所有联机和模组组合。

## 文件与兼容性

- 安装器校验并更新 `Inside the Backrooms_Data` 下的 `StreamingAssets/Languages/Chinese.xml`、`level0`、`globalgamemanagers`，将插件放入 `Plugins/x86_64/ITBZ.dll`。不分发原始游戏资源。
- 原始中文备份为游戏根目录的 `ITB-Chinese-27432716.original.bak`；另两份原始资源备份在 `ITBZ-backup-27432716`。请保留备份。升级游戏前建议先还原。哈希不符时不要强行覆盖，先备份本地改动，再用 Steam 验证文件完整性。Steam 验证不一定删除额外的插件。
- 如果窗口最大化时在进出游戏短暂改变大小，可尝试在“设置 → 屏幕”中选“无边框全屏”和显示器原生分辨率。补丁不会替你切换模式。

## 维护与验证

`translations.json` 为差量语言表。`UI.cpp` 和 `Words.h` 是菜单插件源码。在 VS 2022 的 x64 Native Tools 命令提示符中运行 `cl /std:c++17 /utf-8 /EHsc /MT /O2 /LD UI.cpp /link user32.lib /OUT:ITBZ.dll` 可编译；自行构建后请核对并更新 `Patch.ps1` 的 DLL 校验值。Windows 下可使用 `python -B verify.py "游戏根目录"` 在隔离副本进行文本、安装、重复安装、还原与异常文件保护回归。

项目：青春沿岸（qcya） · 制作：ChatGPT（Codex）｜任务：Inside the Backrooms 简中补译与校订。游戏内容和原版译文归原权利人所有。
