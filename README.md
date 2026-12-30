# 松山猫的 OpenWT Mod 合集

## 陆战 AI 2.1.3 · 最新公测

普通陆历里，AI 会分路抢点，沿途支援队友，提前瞄向可能出现敌人的方向。你可以分别开关「火控调优」和「陆历指挥与近战」。

**安装顺序为地勤站 0.7.6 → 综合补丁 0.1.8 → 陆战 AI 2.1.3。** 适用 OpenWT 1.0.2，构建号 `2.63.0.32-9501ac2dfa2269b3`。

[下载公测版](https://github.com/cnlaosiji/OpenWT-MyMods/releases/tag/mods-0003) · [松山猫的 B 站主页](https://space.bilibili.com/45818767) · [查看源码和构建说明](ai/wop.fc/2.1.3/)

### 怎么安装

1. 退出游戏，打开 [OpenWT 地勤站 0.7.6](https://github.com/cnlaosiji/OpenWT-GroundCrew/releases/tag/v0.7.6)。
2. 在「更新中心 → 游戏版本补丁」安装 [综合补丁 0.1.8](https://github.com/cnlaosiji/OpenWT-GroundCrew-Updates/releases/tag/groundcrew.fixes.v1_0_2-p2-v0.1.8)。仅安装内置基础补丁 0.1.1 不够。
3. 在「更新中心 → 社区精选」找到松山猫的陆战 AI 2.1.3，点「安装测试版」或「升级到测试版」。地勤站会自动下载、校验和安装。也可以在「作者仓库」粘贴下方地址读取目录。

```text
https://github.com/cnlaosiji/OpenWT-MyMods
```

手动下载时，请把同一发行页的 [主包](https://github.com/cnlaosiji/OpenWT-MyMods/releases/download/mods-0003/wop.fc.zip) 和 [适配包](https://github.com/cnlaosiji/OpenWT-MyMods/releases/download/mods-0003/wop.fc.adapter.zip) 放在同一目录，保留原文件名。把文件夹拖到地勤站窗口，核对版本后点击「安装」。请勿混用不同版本。

### 公测说明

本次公测沿用已核验的 2.1.3 原包。你在主包 `mod.json` 中看到的“本机内测”是制作时的历史标注。两个 ZIP 的内容和校验值都没有改动。2.1.3 移除了 2.1.2 新增的侦察监听，保留普通标点、队友支援、指挥和火控。载入闪退是否解决还需要更多对局验证。

[反馈问题](https://github.com/cnlaosiji/OpenWT-GroundCrew/issues/new/choose)时，请写明地勤站、综合补丁和 AI 版本，附上地图、所用载具、两个开关的状态和问题出现的步骤。发送截图或日志前请先检查并遮住个人信息。

### 旧版下载

[陆战 AI 火控调优 1.3.1（mods-0002）](https://github.com/cnlaosiji/OpenWT-MyMods/releases/tag/mods-0002) · [旧版主包](https://github.com/cnlaosiji/OpenWT-MyMods/releases/download/mods-0002/wop.fc.zip) · [旧版适配包](https://github.com/cnlaosiji/OpenWT-MyMods/releases/download/mods-0002/wop.fc.adapter.zip) · [旧版源码及配套说明](https://github.com/cnlaosiji/OpenWT-GroundCrew-Updates/tree/8ce4f77a88de72b1da4b708bcbeaf4bd06864a03/ai)

本合集由松山猫独立维护，属于社区项目，不含游戏本体。作者目录用于展示和下载，安装由地勤站另行校验。

## 作者发布规范

[打包计划示例](plan.json) 中每个 Mod 占一项。把 OpenWT API 2 ZIP 放进本机 packages 目录，执行以下命令。输出目录必须为新目录。

    python tools/publish.py --plan plan.json --out dist/next

- author 是作者显示名。authorUrl 是每个 Mod 可选的作者外链，支持 B 站或其他公开 HTTPS 网址，最长 2048 个 UTF-16 单元。不填时省略该字段。不能填登录凭据、本机地址、IP、非默认端口或脚本地址。
- mirrors 为网盘备用下载列表，无网盘时保留空数组。请勿填写私密提取码。tags 为搜索标签。
- 将输出目录中的全部附件放到同一条 GitHub 正式 Release。每次发布保留所有当前 Mod，版本由各包自己的 mod.json 决定。建议使用 mods-0001 一类合集标签。
- groundcrew-mods.json 保持旧格式。存在作者外链时，工具还生成 groundcrew-mods-v2.json，只有填写了外链的条目包含 authorUrl。两个目录共用同一批 ZIP，无需重复上传。0.6.4 优先读取新版，0.6.3 仍可读取旧版。

[项目许可](LICENSE) · [上游声明](licenses/OpenWT-MIT.txt)
