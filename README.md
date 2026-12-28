# 松山猫的 OpenWT Mod 合集

松山猫个人维护的社区模组，非官方。一个仓库可以收录多个独立更新的 Mod。

**订阅地址**　https://github.com/cnlaosiji/OpenWT-MyMods

在地勤站的「更新中心 → 作者仓库」粘贴上面的地址，点「订阅并读取」。[查看最新发行版](https://github.com/cnlaosiji/OpenWT-MyMods/releases/latest)

## 松山猫 · 陆战 AI 火控调优

适用 OpenWT 1.0.2，构建 2.63.0.32-9501ac2dfa2269b3。当前版本 1.3.1，技术 ID 为 wop.fc。调整陆战 AI 的观察、遮挡判断与行进间射击。

地勤站 0.6.4 的「下载 Mod」会把需要的文件一起下载到同一个文件夹。手动下载时请保留同版的 wop.fc.zip 和 wop.fc.adapter.zip，避免把适配文件作为第二个常规模组安装。下载完成后仍需按[版本对应的源代码及配套工具说明](https://github.com/cnlaosiji/OpenWT-GroundCrew-Updates/tree/8ce4f77a88de72b1da4b708bcbeaf4bd06864a03/ai)处理。作者目录不授予自动安装或签名补丁权限。

[松山猫的 B 站主页](https://space.bilibili.com/45818767)　此链接由作者自行提供，与启动器无关，请仔细甄别。

## 作者发布规范

[打包计划示例](plan.json) 中每个 Mod 占一项。把 OpenWT API 2 ZIP 放进本机 packages 目录，执行以下命令。输出目录必须为新目录。

    python tools/publish.py --plan plan.json --out dist/next

- author 是作者显示名。authorUrl 是每个 Mod 可选的作者外链，支持 B 站或其他公开 HTTPS 网址，最长 2048 个 UTF-16 单元。不填时省略该字段。不能填登录凭据、本机地址、IP、非默认端口或脚本地址。
- mirrors 为网盘备用下载列表，无网盘时保留空数组。请勿填写私密提取码。tags 为搜索标签。
- 将输出目录中的全部附件放到同一条 GitHub 正式 Release。每次发布保留所有当前 Mod，版本由各包自己的 mod.json 决定。建议使用 mods-0001 一类合集标签。
- groundcrew-mods.json 保持旧格式。存在作者外链时，工具还生成 groundcrew-mods-v2.json，只有填写了外链的条目包含 authorUrl。两个目录共用同一批 ZIP，无需重复上传。0.6.4 优先读取新版，0.6.3 仍可读取旧版。

[项目许可](LICENSE) · [上游声明](licenses/OpenWT-MIT.txt)
