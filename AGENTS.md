# 板型称呼

在提示词、文档和交接记录中，按硬件来源理解以下称呼：

| 称呼 | 指代的硬件 |
| --- | --- |
| 原板 | JetKVM 官方的 JetKVM Mini（有线版）和 JetKVM Mini W（Wi-Fi 版）。 |
| 微雪板 | 微雪 ESP32-P4-NANO-WIFI6-DB 开发板。有线或 Wi-Fi 指该板所用的固件。 |
| 衍生板 | 本项目以微雪板为原型，调整原理图并重新设计 PCB 的自制开发板。有线和 Wi-Fi 是同一 PCB 的两种装配。 |

涉及引脚、固件或实测结果时，用“板型 + 网络版本”指明对象，例如“原板 Wi-Fi 版”“微雪板有线版”“衍生板 Wi-Fi 版”。当前可用的构建参数见[硬件板型表](docs/hardware-variants.md)。

# PR Rules

- **Small, focused PRs:** one change per PR, no drive-by refactors.
- **No prose comments:** never narrate code or tests; comment only non-obvious hardware, memory, timing, or protocol constraints.
- **UI PRs:** include screenshots of each affected UI state in the PR description.
- **Device verification:** CI runs host/UI suites.
  - **Regular PRs:** targeted `integration` / `e2e` tests.
  - **Memory / system-resource PRs:** also run `tools/combined_load/run.sh <bench>` (`short`).
  - **Releases (and OTA / leak-risk PRs):** `tools/combined_load/run.sh <bench> --list=full` plus full `integration` and `e2e`.
