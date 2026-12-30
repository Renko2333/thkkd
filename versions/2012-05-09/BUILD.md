# 《东方海惠堂》构建指南 · 2012-05-09

本工程还原的是 2012 年 5 月 9 日发布的日文版 `th_kaikeidou.exe`（Windows x86）。单独复制本目录即可构建，无需其他版本的源码、脚本或缓存。以下命令都在本文件所在的工程根目录中用 PowerShell 执行。

## 构建游戏

已在 Windows 11 x64、[64 位 Python 3.14](https://www.python.org/downloads/windows/) 和系统自带的 `tar.exe` 上验证。脚本不要求安装 Visual Studio。两种模式均使用原版工具链原生编译、资源编译和链接，无需游戏数据或音乐文件。

```powershell
python -B proj/build.py first
```

`first` 是本次构建的名称。脚本在 `build/first/` 中保存结果，不覆盖已有目录。下次构建时改用新名称。默认并行编译数为 4，可用 `--jobs` 指定 1 到 8。

首次构建会下载约 1.21 GB 的文件，核验 SHA-256，解出工具链，然后用 VCBuild 9.0 编译并链接 54 个 C++ 编译单元。工具链缓存完整时，后续构建可直接复用。

### 公开版

没有原版程序时，上面的命令使用工程自带的纯黑占位图标，生成 `build/first/Public/th_kaikeidou.exe`。公开版可以独立构建和验证。若本工程下已有原版程序，可用 `--public` 强制使用占位图标。

```powershell
python -B proj/build.py public --public
```

### 原版匹配

将本版原件放在本工程的 `original/th_kaikeidou.exe`，脚本就会自动选择匹配构建。也可用 `--original` 指定其他位置的文件。以下命令中的路径可换成自己的原件路径。

```powershell
python -B proj/build.py matched --original ".\original\th_kaikeidou.exe"
```

脚本只自动查找当前版本工程下的上述路径。`--original` 与 `--public` 互斥。指定的文件不存在，或找到的原件大小、SHA-256 不符时，构建会报错，不能自动转为公开版。

原件通过整文件校验后，脚本只读取 `MAINICON` 图标组及对应的图标作为构建输入。在临时工程目录中，由原有的 [application.rc](proj/application.rc) 引用临时 ICO，交给 `rc.exe` 编译和 `link.exe` 链接。构建结束后清除临时工程目录。仓库和源码快照中的图标始终是占位图标，链接后不替换任何资源。

## 验证结果

两种验收副本均为 **2,400,256 字节**。看到 `Verified` 后，按本次选择的模式核对输出位置和完整文件 SHA-256。

| 副本 | SHA-256 |
|---|---|
| 公开版 | `fbea0dcf8f99025e551b108d290739a30747a1e08f9132f1a5b4184f90daddbe` |
| 原版匹配（同时用于核验原件） | `b0930fa7700bbd36e4c1ca6b158766f5dc994e5fb0caaa979cd3864016ef4642` |

与本版原件相比，公开版只有图标调色板的 732 字节、像素索引的 1,023 字节及 PE 校验和的 2 字节不同，共 1,757 字节。公开版使用自身的完整散列验收。匹配副本还须与原件逐字节相同，两种验证都不跳过任何区域。

匹配构建已自动执行完整比较。可用以下命令单独复核磁盘上的文件。

```powershell
python -B proj/compare.py ".\original\th_kaikeidou.exe" "build\matched\Release\th_kaikeidou.exe"
fc.exe /B ".\original\th_kaikeidou.exe" "build\matched\Release\th_kaikeidou.exe"
```

[compare.py](proj/compare.py) 先核对第一个文件的大小和散列，再比较两个独立文件的全部字节。`equal` 应为 `true`，`different_positions` 应为 `0`，`ignored_ranges` 应为空。

## 产物和调试

每次构建只生成所选模式的验收副本。将下表的 `<名称>` 换成本次构建名，如 `first`、`public` 或 `matched`。

| `build/<名称>/` 下的路径 | 用途 |
|---|---|
| `native/game.exe`、`native/game.pdb` | 本次 VCBuild 的原生程序和配套调试符号 |
| `native/game.map`、`native/vcbuild*.log` | 链接映射和各次构建日志 |
| `source/` | 源码、头文件和含占位图标的工程快照 |
| `Public/th_kaikeidou.exe` | 公开版验收副本 |
| `Release/th_kaikeidou.exe` | 原版匹配验收副本 |
| `inputs.json`、`compile.json`、`native.json` | 构建模式、实际图标散列、环境、输入、编译记录和原生产物信息 |
| `identity.json` | 验收基准、比较方式、构建标识及副本中实际改变的每个字节 |

调试时请配套使用同一次构建的 `native/game.exe`、`native/game.pdb` 和 `source/`。编译器使用 `/Zi` 生成类型和行号信息。`native.json` 中的 `pdb_sources` 列出匹配数、校验不符和缺少记录的源码。

原生 EXE 保留本次构建的时间戳和 PDB GUID。[identity.py](proj/identity.py) 在独立副本中恢复 COFF 文件头和调试目录的时间戳（UTC 2012-05-09 14:06:43），恢复 CodeView 中的 PDB GUID（`4a8154ef-efd8-484a-b46b-894b899822d8`），再重新计算 PE 校验和。脚本逐项核对改动范围，保留原生 EXE 和 PDB。最终程序记录的是原版 PDB 的标识。

## 修改源码后验证

游戏各编译单元都从 [GV.h](include/GV.h) 引入公共声明。单独检查结构体时，请包含 [define.h](include/define.h)。它先定义数组容量，再在末尾引入 [struct.h](include/struct.h)。

含日文的 C++ 源码和 `.vcproj` 工程文件使用 CP932 编码，工程 XML 声明为 `shift_jis`。`.sln` 解决方案使用带 BOM 的 UTF-8。保存时请保留文件的原编码和行尾。常规构建校验 `src/` 和 `include/` 中各文件的路径及内容，哪怕只改注释也会改变源码散列。

修改源码后，可先生成原生程序，再按构建时记录的模式验证。下面分别给出两种模式的命令。如果使用默认位置的原件，匹配构建的两条命令均可省略 `--original` 及其路径。

```powershell
python -B proj/build.py local --native-only --public
python -B proj/identity.py local --check-edits

python -B proj/build.py localmatch --native-only --original ".\original\th_kaikeidou.exe"
python -B proj/identity.py localmatch --check-edits --original ".\original\th_kaikeidou.exe"
```

`--native-only` 允许源码散列变化，仍核对工具链、工程配置和编译单元，并在生成原生 EXE 和 PDB 后停止。`--check-edits` 检查当前源码与编译快照是否一致，重新核对 OBJ、EXE、PDB 和构建日志，再执行本模式的完整文件验证。此时不能更换图标或切换模式。若两条命令之间改过源码，请换新名称重新编译。

通过验证后才会写入对应的验收副本并打印 `Verified SOURCE_SHA`。脚本不会修改源码或登记的散列。正式更新 [project.py](proj/project.py) 中的 `SOURCE_SHA` 前，两种模式应给出相同的源码散列，并用上文的比较命令复核匹配副本（将 `matched` 换成 `localmatch`）。更新后用新名称分别执行两种常规构建并复核。保持 `TARGET_SIZE`、`TARGET_SHA` 和 `PUBLIC_SHA` 不变。

## 本版的构建环境

- Visual C++ 2008 Express SP1，使用 x86 版 CL 15.00.30729.1、LINK 9.00.30729.1、VCBuild 9.0 和 VC++ 9.0 静态运行库。
- [Windows Server 2003 SP1 Platform SDK](https://www.microsoft.com/en-us/download/details.aspx?id=15656)，使用其 Win32 和 CRT 头文件、x86 导入库。资源编译器和清单工具取自 VC++ 2008 随附的 Windows SDK 6.0A。
- [DX Library 2.24c](https://dxlib.xsrv.jp/dxolddload.html)，使用原包中供 Visual C++ 工程使用的头文件和库。

游戏的 Release 配置用 [`/MT`](https://learn.microsoft.com/en-us/cpp/build/reference/md-mt-ld-use-run-time-library) 静态链接 `LIBCMT.lib`。VCBuild、`cl.exe` 和 `link.exe` 本身依赖 `MSVCR90.dll`。Windows [优先查找已安装的并行程序集](https://learn.microsoft.com/en-us/windows/win32/sbscs/assembly-searching-sequence)，因此构建工具实际加载的 DLL 版本可能与 `build/vc9-inputs/` 中的副本不同。

[build.py](proj/build.py) 使用以下搜索顺序。若在 Visual C++ 2008 中手动配置，可在“工具 → 选项 → 项目和解决方案 → VC++ 目录”中选择 Win32，分别设置这两项。

- **包含文件**　Platform SDK 的 `Include`、`Include\crt`，然后是 VC++ 和 DX Library 的头文件目录。若 [graph.cpp](src/graph.cpp) 中的 `pow(10, place)` 报 C2668（重载调用不明确），请检查 `Include\crt` 是否排在 VC++ 头文件目录之前。这里需要旧版 `math.h` 的 `pow(int, int)` 重载，改成 `pow(10.0, place)` 会改变生成的代码。
- **库文件**　VC++、Platform SDK、DX Library。若同时保留 Windows SDK 6.0A 的库目录，请把 Platform SDK 的 Win32 `Lib` 放在它之前。用 6.0A 的导入库也能成功链接，但会改变 EXE 的文件头和导入表。

上述组合已验证可以复现原版，无法据此唯一确定作者电脑上安装的全部软件。

## 初次下载与离线构建

[prepare.py](proj/prepare.py) 按文件长度及 SHA-256 校验四个原始包。下载失败或需要离线准备时，将完整文件按原文件名放入 `build/downloads/`。

| 文件 | 大小（字节） |
|---|---:|
| [VS2008ExpressWithSP1ENUX1504728.iso](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso) | 784,902,144 |
| [5.2.3790.1830.15.PlatformSDK_Svr2003SP1_rtm.img](https://download.microsoft.com/download/7/5/e/75ec7f04-4c8c-4f38-b582-966e76602643/5.2.3790.1830.15.PlatformSDK_Svr2003SP1_rtm.img) | 414,361,600 |
| [DxLib_VC2_24c.exe](https://dxlib.xsrv.jp/DxLib/DxLib_VC2_24c.exe) | 4,640,592 |
| [dgca_v110.zip](https://web.archive.org/web/20130625042905id_/http://www.emit.jp/dgca/dgca_v110.zip) | 1,474,525 |

脚本直接读取微软镜像，按安装数据库中的文件清单提取工具、头文件和库，无需挂载镜像或运行安装程序。

DX Library 2.24c 使用 DGCA 自解压包。脚本读取其中的压缩数据，不启动自解压程序。解包工具来自 [DGCA 作者发布页的网页存档](https://web.archive.org/web/20130430175713id_/http://www.emit.jp/dgca/dgca.html)。脚本另行核验 `dgcac.exe` 的 SHA-256，再在临时目录中运行它，检查目录清单、文件大小和 CRC，保留 2 个头文件和 16 个库。

可运行 `python -B proj/prepare.py` 单独准备或核对依赖。脚本在 `build/vc9-inputs/` 中校验 1,463 个工具链文件及 16 个 VCBuild 文件。缓存完整时，后续构建无需联网。

## Visual Studio 工程

直接在 IDE 中构建时使用工程内的占位图标。自动查找原件、按模式验证及生成独立副本均由脚本完成。

如已在 Visual C++ 2008 SP1 中按上述顺序配置头文件和库目录，可直接打开 [proj/th_kaikeidou.sln](proj/th_kaikeidou.sln)。

- `Release | Win32` 输出到 `proj/Release/`，EXE 记录本机的 PDB 路径。
- `Debug | Win32` 输出到 `proj/Debug/`，使用 `/MTd` 和 2.24c 原包中的调试库，支持增量链接。

脚本用 VCBuild 构建该解决方案中 [C++ 工程](proj/th_kaikeidou.vcproj) 的 Release 配置。各单元共用相同的编译设置。工程显式设置 `/MT /GL /W3`，`/Od /Ob0 /GS /fp:precise` 采用 VC9 的默认值，因此编译日志中不会逐项列出。链接时启用 `/LTCG`，按工程顺序传入 OBJ。[属性表](proj/build.vsprops) 指定并行编译、输出目录、映射文件和原版 PDB 路径。进行整文件比较时请使用脚本生成的 `Release/` 原版匹配副本。

## 常见问题

- **输出目录已存在**　每次新构建换一个名称。`build.py` 和 `identity.py` 分步执行时，两条命令使用同一个名称。
- **PDB 源码校验提示**　VC9 有时会在 28 KiB 读取块的边界切开日文双字节字符。先确认源码编码及快照，再查看 `native.json`。此提示不改写 PDB，也不改变最终 EXE 的验收条件。
- **VCBuild 重试**　旧版工具偶尔启动失败，`mt.exe` 也可能在嵌入清单后报告 `C101008D`。脚本保留各次日志，检查链接输入次序，并要求链接器仅实际启动一次。若原生 PE 校验和为零，还须确认重试成功且清单报错时与重试后的 EXE 长度和 SHA-256 相同。旧输出缺少相应记录时请重新构建。
- **链接日志**　手动排查库搜索路径时可用 `/VERBOSE:LIB`。Release 配置启用 [`/OPT:ICF`](https://learn.microsoft.com/en-us/cpp/build/reference/opt-optimizations) 合并内容相同的函数或数据。额外指定 `/VERBOSE`、`/VERBOSE:REF` 或 `/VERBOSE:ICF` 可能使 VC9 链接器保留另一份副本，从而改变地址和最终文件。核对原版前请恢复原有链接选项并重新构建。
- **验证失败**　先确认原版程序的日期，再核对源码、依赖和日志。脚本保留已完成的原生构建，方便定位差异。

运行游戏时还需自行提供本版的 `dat.dxa` 和 `bgm.dxa`，这两个文件不参与构建和验证。
