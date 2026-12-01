# JKSV-NS2

Nintendo Switch 2 存档管理工具 · A save manager for Nintendo Switch 2

[简体中文](#简体中文) · [English](#english) · [下载 / Downloads](https://github.com/Aster145/JKSV-NS2/releases/latest)

## 简体中文

JKSV-NS2 是 [J-D-K（JK）的 JKSV](https://github.com/J-D-K/JKSV) 在 Switch 2 / kaiHEN 上的移植版，由果冻扭扭维护。可以把游戏存档备份到 SD 卡，从备份恢复存档，也可以通过局域网 FTP 把备份传到电脑。

### 安装与使用

1. 下载 **1.0.2** 的 [SD 卡安装包](https://github.com/Aster145/JKSV-NS2/releases/download/v1.0.2/JKSV-NS2-1.0.2.zip)，把里面的 `switch` 文件夹合并到 SD 卡根目录。升级时也可以只替换 [NRO 程序文件](https://github.com/Aster145/JKSV-NS2/releases/download/v1.0.2/JKSV-NS2-1.0.2.nro)。
2. 在 kaiHEN 自制软件菜单中打开 **JKSV-NS2**。标准安装位置是 `sdmc:/switch/JKSV-NS2/JKSV-NS2.nro`。备份保存在 `sdmc:/JKSV/`，程序日志 `JKSV-NS2.log` 在 NRO 旁边。
3. **界面语言默认跟随主机。** 如需固定语言，打开设置，在红色的第一项「界面语言」上按 **A**。用方向键从全部 16 个语言包中选择，按 **A** 保存或 **B** 取消。重启 JKSV 后生效。

从 1.0.1 升级时，原来的简体中文设置会转为「跟随系统」，手动选择的英语或日语会保留。部分译文缺失时会显示英语。

**FTP 传输。** 打开「工具 → FTP 服务」，在同一局域网的电脑上连接页面显示的地址。使用端口 **1337**、匿名登录和被动模式。FTP 根目录对应 SD 卡根目录，打开 `/JKSV/` 就能找到备份。按 **B** 退出 FTP 页面并停止服务。

**游戏封面与显示。** JKSV 从主机系统读取游戏封面。系统没有返回可用封面时会显示编号占位图。启动时优先使用加速渲染，如遇花屏，可按住左肩键 **L** 启动，使用软件渲染。

### 构建与致谢

使用 devkitPro、ounce-devkit 和与当前 newlib ABI 匹配的 `libounce_core.a`。仓库已包含修改后的 FsLib 和 SDLLib。发行版关闭 curl 和远程云存储，SD 卡 FTP 服务可独立使用。[构建说明](BUILDING-NS2.txt) · [上游版本记录](UPSTREAM.json)

原版作者为 [J-D-K（JK）](https://github.com/J-D-K/JKSV)。Switch 2 版由**果冻扭扭**维护，哔哩哔哩账号为**果冻扭扭扭**。感谢 Iguniisu 的原图标、Twemoji 图形、yellows8 的系统字体示例，以及 JKSV 的翻译贡献者。[JKSV 许可证（GPL-3.0）](LICENSE) · [Twemoji 许可（CC BY 4.0）](https://creativecommons.org/licenses/by/4.0/) · [支持原作者](https://ko-fi.com/W7W51JF9W6)

## English

JKSV-NS2 is a Switch 2 port of [JKSV by J-D-K (JK)](https://github.com/J-D-K/JKSV), maintained by 果冻扭扭 for kaiHEN. Back up game saves to an SD card, restore a backup, or transfer saves to a computer over FTP on your local network.

### Installation and use

1. Download the [SD card package for release **1.0.2**](https://github.com/Aster145/JKSV-NS2/releases/download/v1.0.2/JKSV-NS2-1.0.2.zip) and merge its `switch` folder into the root of your SD card. To upgrade an existing installation, you can also replace just the [NRO file](https://github.com/Aster145/JKSV-NS2/releases/download/v1.0.2/JKSV-NS2-1.0.2.nro).
2. Open **JKSV-NS2** from the kaiHEN homebrew menu. The package installs the app at `sdmc:/switch/JKSV-NS2/JKSV-NS2.nro`. Backups are stored in `sdmc:/JKSV/`. The app writes `JKSV-NS2.log` next to the NRO.
3. **The interface follows the console language by default.** To choose one of the 16 built-in language packs, open Settings and press **A** on the first item, **Interface language**, highlighted in red. Use the directional buttons to select a language, press **A** to save or **B** to cancel, then restart JKSV to apply a saved choice.

When upgrading from 1.0.1, the previous Simplified Chinese setting becomes **System language**. Saved English and Japanese selections carry over. Missing translations appear in English.

**FTP transfers.** Open the FTP server from the Extras menu. Connect to the address shown on screen from a computer on the same local network. Use port **1337**, anonymous login, and passive mode. The FTP root is the root of the SD card. Open `/JKSV/` to find your backups. Press **B** to leave the FTP screen and stop the server.

**Game icons and rendering.** The app reads game icons from the console and shows a numbered placeholder when the system cannot provide an icon. It tries accelerated rendering first. If the screen appears garbled, hold the **L** shoulder button while launching to select software rendering.

### Building and credits

Building requires devkitPro, ounce-devkit, and a `libounce_core.a` built against the same newlib ABI as your compiler. The modified FsLib and SDLLib sources are included. The release build disables curl and remote cloud storage. The SD card FTP server works independently. [Build instructions](BUILDING-NS2.txt) · [Upstream revisions](UPSTREAM.json)

[J-D-K (JK)](https://github.com/J-D-K/JKSV) created JKSV. **果冻扭扭** maintains this Switch 2 port and uses **果冻扭扭扭** on Bilibili. Thanks to Iguniisu for the original icon, Twemoji for the artwork, yellows8 for the system-font example, and everyone who translated JKSV. [JKSV license (GPL-3.0)](LICENSE) · [Twemoji license (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/) · [Support the original author](https://ko-fi.com/W7W51JF9W6)
