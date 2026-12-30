# 复建与源码索引

## 构建输入

本目录以 [build.py](build.py) 为入口。保留 UTF-8 原始字节和换行。切勿在保存源码时批量调整行尾或删除片段开头和结尾的空白。脚本只读取这里的源码，在内存中拼接 UTF-8 文本并生成 ZIP。默认只核对，不会联网或接触游戏目录。

| 源码 | 用途 |
| --- | --- |
| [mod.json](src/mod.json)、[policy_common.das](src/scripts/policy_common.das) | API 2 主包的清单和独立火控策略 |
| [command](src/command/) | 按顺序拼装指挥公共模块，含地图引导、任务分配、烟具槽表和开局交接 |
| [game](src/game/) | 运行时回调。director 为指挥与烟雾视野，navigation 为路径选择，survival 为受损判断，m56 为限位转车，team-reports 为目视和支援 |
| [gui](src/gui/) | 选项、标点和界面源码片段 |
| [combined.json](src/combined.json) | 双开投影的成员名称、字节范围、短替换和源文件引用 |
| [host](src/host/) | 单开火控、单开指挥、侦察前置兼容规则及桥接模板、兼容指纹 |
| [backend](src/backend/) | 首车编队的 Python 增量 |
| [expected.json](expected.json) | 六件输出、合成后帮助模块及编队脚本的参考 SHA-256 |

每条替换以原件 UTF-8 字节为坐标，格式为 `[起点, 终点, 替换]`。区间含起点、不含终点，起终点相同表示插入。替换可以是短字符串，也可以是 `source` 数组。后一种把列出的文件按顺序原样连接。单开规则中 `shared` 为真时，复用双开规则里该成员的完整差分。命名带数字的片段按原件偏移定位。文件后缀 `.inc` 表示脚本中的局部代码。

## 生成并核对

```powershell
python -I -B build.py --out out
```

六件产物都通过 [参考指纹](expected.json) 后才会写出。同名目录已存在时会拒绝覆盖。前两件是模组附件，后四件是供地勤站构建使用的配套输入。

- `out/delivery/wop.fc.zip`
- `out/delivery/wop.fc.adapter.zip`
- `out/delivery/roster.delta.json`
- `out/delivery/artifacts.json`
- `out/pair/bridge.py`
- `out/pair/pins.json`

构建器也在内存中验证桥接模板注入适配数据后的摘要和 Python 语法。这里不生成签名、发布目录或安装回执。修改源码后原版指纹校验应失败，修改版需要单独版本和配套验证。

## 可选的原版投影检查

有合法获取的同构建、未打补丁的隔离副本时，可用其 Python 环境执行附加验证。将以下示例中的目录换成隔离副本，不要指向个人游戏目录。

```powershell
$stock = 'OpenWT-clean'
& "$stock/runtime/python/python.exe" -I -B build.py --stock $stock
```

额外检查需要隔离副本中的 `client/game.vromfs.bin`、`client/gui.vromfs.bin`、`tools/wtvromfs.py`、归档读取工具依赖的 zstandard 和 `backend/task_actor_roster.py`。构建器验证工具与归档的固定摘要，在内存中执行三种开关投影共 26 条成员检查和一次编队检查。无需启动游戏。

另有一项 `--combat-pre 文件路径` 可选检查。文件须为同构建上游经适配的综合补丁 GUI 前置处理后、模组介入前的 `scripts/offline/combat.nut`。用于确认既有侦察兼容路径，清洁原件不能代替这一前置版本。没有该文件可以省略，常规复建不受影响。

## 输出稳定性

本版本按名称排序，使用固定时间、文件权限和 DEFLATE 压缩等级 9。已在 Windows CPython 3.14.5 与 3.15.2、zlib 1.3.1.zlib-ng 复核相同输出。校验失败时先检查换行、Python 版本和压缩器版本。
