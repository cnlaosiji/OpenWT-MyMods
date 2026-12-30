# 来源和许可

Copyright © 2026 cnlaosiji and contributors.

本目录由松山猫维护的自写策略、适配代码、构建脚本与说明沿用项目的 [GNU GPL 第 3 版](LICENSE)，许可标识为 `GPL-3.0-only`。与 OpenWT 对接时保留 [OpenWT Contributors 的 MIT 声明](licenses/OpenWT-MIT.txt)。分发时请保留许可与相应源码。

## 代码来源

- 主包的独立火控策略沿用公开的 [wop.fc 1.3.1 源码](https://github.com/cnlaosiji/OpenWT-GroundCrew-Updates/tree/8ce4f77a88de72b1da4b708bcbeaf4bd06864a03/ai)。本目录包含复建 2.1.3 所需的实际内容。
- 指挥、自保、地图支援、编队和适配差分使用本项目的 2.1.3 源码。地图引导表为目标构建离线关卡和导航数据的计算结果。车型表保存对接标识、快车筛选和烟具槽位等派生规则。未包含服务器回放、真人轨迹、热力图网站数据、玩家名单或存档。
- 差分中保留必要的上游接口名、类型、短语句和原始成员摘要。游戏原版归档、地图底图、模型、贴图、音频、运行时和第三方依赖均未附带。
- 地勤站的安装、校验与恢复程序由 [OpenWT 地勤站项目](https://github.com/cnlaosiji/OpenWT-GroundCrew) 单独维护。此目录只构建模组及其适配输入。

本项目与 Gaijin Entertainment 及 OpenWT 上游维护者无隶属关系。游戏名称、标识和游戏资源的权利归相应权利人。上述自写代码许可不授予游戏原件或其他独立作品的权利。
