# cnlaosiji 的 OpenWT Mod 合集

个人作品仓库，非官方。一个仓库可以包含多个独立更新的 Mod。订阅地址为 https://github.com/cnlaosiji/OpenWT-MyMods 。本仓库私有测试期间仅授权协作者可访问，启动器不读取个人账号凭据。

## 陆战 AI · 仿玩家向火控调优

适用 OpenWT 1.0.2，构建 2.63.0.32-9501ac2dfa2269b3。版本 1.3.1，ID 为 wop.fc。调整观察与遮挡判断、行进间射击等行为。完整功能同时需要 wop.fc.zip 和 wop.fc.adapter.zip。请勿把适配包当成另一个常规模组安装。

[版本对应的源代码和构建工具](https://github.com/cnlaosiji/OpenWT-GroundCrew-Updates/tree/8ce4f77a88de72b1da4b708bcbeaf4bd06864a03/ai) · [项目许可](LICENSE) · [上游声明](licenses/OpenWT-MIT.txt)

## 维护方式

[打包计划](plan.json) 中每个 Mod 各占一项。给维护者提供对应的 Mod ID、版本、网盘名称和完整公开分享链接即可。没有网盘时保留空数组。不要提交网盘账号、密码或私密令牌。

把原始 ZIP 放到本机 packages 目录，执行以下命令创建一次全量目录快照。输出目录须为新目录。

    python tools/publish.py --plan plan.json --out dist/release-1

同一份 Release 需要带上生成的 groundcrew-mods.json 和其中提到的所有原件，包括本次没有更新的其他 Mod。目录标签和各 Mod 版本独立。下载时只选需要的包。网盘和 GitHub 应提供同一文件。目录不授予自动安装或地勤站签名补丁权限。
