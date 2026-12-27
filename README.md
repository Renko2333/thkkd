# 東方海恵堂　～ Marine Benefit.

**简体中文** · [English](README.en.md)

《东方海惠堂》日文原版的反编译项目。

游戏主体已用 C++ 还原，重新构建的 `th_kaikeidou.exe` 与日文原版逐字节一致。

跨平台支持、录像回放和练习器等功能见增强版 [thkkd-plus](https://github.com/Renko2333/thkkd-plus)。

## 版本

仓库根目录是 2013 年 8 月 5 日的主工程。每个版本都包含完整的源码、Visual Studio 解决方案和构建验证工具，可以单独复制使用。两版的目标程序均为 Windows x86 版 `th_kaikeidou.exe`，大小均为 3,208,192 字节。

| 日文原版 | 工程目录 | 目标程序 SHA-256 |
|---|---|---|
| 2013-08-05 | [根目录](./) | `14547c3d93c24b90563c241dc257b3b17021fd6e3d8f48e4ab009a7b9154fd61` |
| 2013-06-03 | [versions/2013-06-03/](versions/2013-06-03/) | `9940c6950fcd69bb0015d8af1413b6255cea5e1487ea5293122e09c479986146` |

## 主工程完成度

| 项目 | 结果 |
|---|---:|
| 游戏函数还原 | ![](docs/progress.svg) **100%** |
| 可执行文件匹配 | ![](docs/progress.svg) **100%** |
| 已还原的游戏函数 | 639 / 639 |
| 匹配的指令字节 | 855,843 / 855,843 |
| 游戏主体剩余汇编代码 | 0 字节 |
| 匹配的文件字节 | 3,208,192 / 3,208,192 |
| 差异字节 | 0 |
| 可复现构建 | 已验证 |

指令字节统计包括 639 个游戏函数和 3 个由 VC++ 生成的数学辅助函数。

## 构建依赖

已在 Windows 11 x64 上使用 [Python 3.14（64 位）](https://www.python.org/downloads/windows/) 和系统自带的 `tar.exe` 验证构建。

首次构建时，脚本会从微软和 DX Library 官网下载约 799 MB 的文件，校验 SHA-256 后自动准备以下依赖。

- Microsoft Visual C++ 2008 Express SP1（x86，含 VCBuild 9.0）
- Windows SDK 6.0A
- Visual C++ 9.0 静态运行库
- DX Library 3.09

无需安装 Visual Studio，也无需原版游戏。再次构建时可直接使用本地缓存。

## Visual Studio 工程

已安装 Visual C++ 2008 SP1 并配置好 DX Library 3.09 的头文件和库目录时，可打开 [th_kaikeidou.sln](th_kaikeidou.sln)，选择 `Release | Win32` 构建。程序和调试符号位于 `proj/Release/`，使用本机的 PDB 路径。

`Debug | Win32` 用于开发调试，按 VC++ 2008 的 Win32 向导和 [DX Library 当年的设置说明](https://dxlib.xsrv.jp/use/dxuse_vc2008express.html)重建。它使用 `/MTd` 和 3.09 完整开发包中的 x86 调试库（`*_d.lib`），支持增量链接，在游戏画面左上角显示关卡帧数。输出位于 `proj/Debug/`。下方脚本仅准备和验证 Release 构建。

[C++ 工程](proj/th_kaikeidou.vcproj)由 VCBuild 9.0 保存。源文件名和解决方案资源管理器中的分组按功能重建。VCBuild 保存时会按名称排列各组内的文件，链接时按工程中的顺序传入目标文件。

下方脚本使用 VCBuild 构建同一个工程。[构建属性表](proj/build.vsprops)单独设置并行编译、输出目录、映射文件以及写入 EXE 的原版 PDB 路径。

## 构建与验证

在所选版本的工程目录打开 PowerShell。构建六月版时，先从仓库根目录执行 `Set-Location versions/2013-06-03`。以下命令和路径均相对于所选工程，各版本分别使用自己的依赖缓存和输出目录。

```powershell
python -B proj/build.py first
```

`first` 是本次构建的名称，对应输出目录 `build/first/`。再次构建时，换一个未使用的名称即可。

**`native/` — 原生构建**

脚本先用 Visual C++ 2008 编译、链接游戏，在 `build/first/native/` 下生成 `game.exe` 和配套的调试符号文件 `game.pdb`。这份 EXE 保留了本次构建的时间戳和 PDB 的唯一标识（GUID），可用于调试。

编译器使用 `/Zi` 生成类型和行号信息。调试时请使用同一次构建的 `game.exe`、`game.pdb` 和 `build/first/source/` 下的源码快照。含日文的游戏源码使用 CP932 编码。

脚本将本机 PDB 记录的源码校验值与快照逐文件核对，并在 `native.json` 的 `pdb_sources` 中记录匹配数量、校验不符的文件和缺少记录的文件。在本项目的测试中，日文双字节字符跨越 28 KiB 读取块边界时，VC9 有时会记录不同的校验值。这项调试提示不改写 PDB，也不影响最终 EXE 的验收条件。

Windows SDK 6.0A 的 `mt.exe` 嵌入链接器生成的应用程序清单。如果 VCBuild 暂时无法启动构建工具或写入清单，脚本会重试并保留每次的日志。每次链接请求都必须列出相同顺序的 OBJ，且链接器必须实际启动一次。

`mt.exe` 有时在嵌入清单后、写入 PE 校验和之前报告 `C101008D`。脚本在重试前记录当时的 EXE 大小和 SHA-256。若原生校验和仍为零，验证要求重试成功、未重新链接，且重试前后的 EXE 大小和 SHA-256 都相同。`native.json` 记录各次构建的日志信息、文件中的校验和及独立计算的值。脚本原样保留 VCBuild 输出的 EXE。

如果旧构建的原生校验和为零，且缺少重试前的 `manifest_error_image` 记录，需要使用新名称重新构建才能用当前脚本验证。

**`Release/` — 最终程序**

脚本再复制一份 `game.exe`，在副本中恢复原版的构建时间戳和 PDB GUID，并重新计算 PE 校验和。这个过程不改变游戏代码。

最终生成的 `build/first/Release/th_kaikeidou.exe` 与日文原版逐字节一致。脚本会自动核对文件大小和 SHA-256。

如有相同日期的日文原版，可将示例中的原版程序路径替换为实际路径，直接逐字节比较。`compare.py` 会先核对原版文件的大小和 SHA-256，避免混用版本。

```powershell
python -B proj/compare.py "original\th_kaikeidou.exe" "build\first\Release\th_kaikeidou.exe"
fc.exe /B "original\th_kaikeidou.exe" "build\first\Release\th_kaikeidou.exe"
```

### 验证源码改动

默认构建会核对当前版本登记的源码散列。修改 C++ 源码或头文件后，可先原生构建，再用同一次构建的产物验证改动。

```powershell
python -B proj/build.py local --native-only
python -B proj/identity.py local --check-edits
```

第一条命令生成 `build/local/native/` 中的 EXE 和 PDB。第二条命令要求工作区源码与编译快照一致，重新核对工具链、工程和构建产物。只有最终 EXE 的大小和完整 SHA-256 都符合原版时，才会写入 `build/local/Release/` 并显示已验证的 `SOURCE_SHA`。这两条命令都不会改写源码或登记的散列。

## 运行游戏

运行游戏时需自行提供同版本的 `dat.dxa` 和 `bgm.dxa`。

## 许可

本项目为非官方反编译项目。MIT 许可证仅适用于本项目的自有源码及构建脚本。

《东方海惠堂》由原色空間制作，是东方 Project 的二次创作。原版程序、游戏数据、图像、音乐、音效及文本等内容的著作权归各自的权利人所有。东方 Project 相关权利归上海爱丽丝幻乐团（ZUN）所有。
