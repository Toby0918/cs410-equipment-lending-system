# cs410-equipment-lending-system
CS410 Fall 2026 — Project 5: University Equipment Lending System.
CS410 2026 年秋季课程项目 5：大学设备借用系统。

## Project goal / 项目目标

The University Equipment Lending System will help track equipment by adding new equipment, keeping track of who borrowed it, when it is due, and its availability, so that equipment can be returned to the university when appropriate.
大学设备借用系统旨在登记设备，跟踪借用者、到期时间和可用状态，帮助设备按要求归还学校。

## Repository structure / 仓库结构

| Path / 路径 | Purpose / 用途 |
| --- | --- |
| `include/` | C++ headers and public interfaces. / C++ 头文件与公开接口。 |
| `src/` | C++ implementations and the application entry point. / C++ 实现与主程序入口。 |
| `tests/` | Automated test source files. / 自动化测试源文件。 |
| `docs/` | Requirements, architecture diagrams, design notes, and team documentation. / 需求、架构图、设计说明与团队文档。 |

The layout follows the CS410 Week 6.2 Sprint 0 slides, pages 6–8. Empty directories were initially tracked using `.gitkeep` placeholders. Remove a placeholder when its directory contains project files.
目录结构参考 CS410 Week 6.2 Sprint 0 课件第 6–8 页。空目录最初通过 `.gitkeep` 占位文件纳入版本管理；目录中加入实际项目文件后，可删除相应占位文件。

## Milestone 1 requirements and product backlog / 里程碑 1 需求与产品待办

The M1 backlog records the project goal, stakeholders, requirements, user stories, acceptance criteria, and open policy questions. The six core user stories are labeled `Must`. [Project goal](https://github.com/Toby0918/cs410-equipment-lending-system/issues/24) · [Requirements and issues](https://github.com/Toby0918/cs410-equipment-lending-system/issues) · [Product backlog board](https://github.com/users/Toby0918/projects/2)

M1 待办记录项目目标、利益相关方、需求、用户故事、验收标准和待确认的规则。以下六条核心用户故事均标为 `Must`。

| User story / 用户故事 | Issue |
| --- | --- |
| Search equipment by name / 按名称搜索设备 | [#1](https://github.com/Toby0918/cs410-equipment-lending-system/issues/1) |
| Add equipment to inventory / 登记设备 | [#2](https://github.com/Toby0918/cs410-equipment-lending-system/issues/2) |
| Register borrowers and check eligibility / 注册借用人并核对资格 | [#3](https://github.com/Toby0918/cs410-equipment-lending-system/issues/3) |
| Check out equipment and calculate the due date / 借出设备并计算到期日 | [#14](https://github.com/Toby0918/cs410-equipment-lending-system/issues/14) |
| Process a return and record condition / 归还设备并记录状况 | [#15](https://github.com/Toby0918/cs410-equipment-lending-system/issues/15) |
| View availability and overdue loans / 查看可用设备与逾期借用 | [#16](https://github.com/Toby0918/cs410-equipment-lending-system/issues/16) |

Quality requirements cover preserving loan and return history, restricting staff operations to authorized users, and a one-minute checkout target whose measurement conditions still need confirmation. [Data integrity](https://github.com/Toby0918/cs410-equipment-lending-system/issues/6) · [Staff authorization](https://github.com/Toby0918/cs410-equipment-lending-system/issues/12) · [Usability](https://github.com/Toby0918/cs410-equipment-lending-system/issues/13)

质量要求包括保留借还历史、限制只有授权人员可以执行管理操作，以及一分钟完成借出的易用性目标。该目标的测量条件仍待确认。

## Milestone 2 architecture and design / 里程碑 2 架构与设计

[Submitted design PDF / 提交版 PDF](docs/Project5_Milestone2_Architecture_Design_2026-10-16.pdf) · [Editable Markdown and UML / 可编辑设计文档与 UML](docs/Project5_Milestone2_Architecture_Design_2026-10-16.md)

## Milestone 3 search / 里程碑 3 设备名称搜索

The command-line application searches four sample equipment records from the classroom demo. It matches partial names, ignores English letter case and surrounding ordinary spaces, and displays each match with its asset tag, name, and status. Registration of equipment in the team inventory is tracked in [Issue #2](https://github.com/Toby0918/cs410-equipment-lending-system/issues/2).

命令行程序使用课堂演示的四条样例设备记录。搜索支持部分名称，忽略英文字母大小写和关键词两端的普通空格，并显示每条匹配设备的资产编号、名称和状态。团队库存的设备登记由 [Issue #2](https://github.com/Toby0918/cs410-equipment-lending-system/issues/2) 跟踪。

| CLI input / 命令行输入 | Expected result / 预期结果 |
| --- | --- |
| Enter `1`, then type `CaMeRa`. / 输入 `1`，再输入 `CaMeRa`。 | Two camera records and `Matches: 2`. / 显示两条相机记录和 `Matches: 2`。 |
| Enter `1`, then type `laptop`. / 输入 `1`，再输入 `laptop`。 | `No matching equipment found.` |
| Enter `1`, then press Enter at the keyword prompt. / 输入 `1`，在关键词提示处直接按回车。 | `Please enter a nonblank keyword.` |

Press Enter after each input. Enter `0` at the menu to exit.
每项输入后按回车。在主菜单输入 `0` 退出。

GoogleTest 1.18.0 is obtained through CMake FetchContent when `BUILD_TESTING` is enabled. Internet access is required to download the dependency when it is not already cached.
开启 `BUILD_TESTING` 时，CMake 通过 FetchContent 获取 GoogleTest 1.18.0；本机尚无依赖缓存时，下载需要联网。

## Milestone 4 Tested MVP / 里程碑 4 测试版 MVP

The M4 baseline supported name search on sample inventory. [PR #41](https://github.com/Toby0918/cs410-equipment-lending-system/pull/41) added model-level return coordination for an existing loan and matching equipment. The verified baseline passed 46 tests in Ubuntu CI, including normal, damaged, repeated, and rejected returns. [M4 baseline CI](https://github.com/Toby0918/cs410-equipment-lending-system/actions/runs/46831989470)

M4 基线支持样例库存中的名称搜索。PR #41 增加了已有借用记录与对应设备的归还操作。基线在 Ubuntu CI 通过 46 项测试，覆盖正常归还、损坏归还、重复归还及拒绝归还后的状态保持。

## Milestone 5 Final Engineering Release / 里程碑 5 最终工程发布

[PR #50](https://github.com/Toby0918/cs410-equipment-lending-system/pull/50) connects borrower registration, inventory search and availability, checkout, returns, and overdue reporting in one CLI session. The merged build at [6a750ec](https://github.com/Toby0918/cs410-equipment-lending-system/commit/6a750ec956ee28eded96fac63dedc5a7710ee313) passed all 101 tests on Windows and in [Ubuntu CI](https://github.com/Toby0918/cs410-equipment-lending-system/actions/runs/47673111185).

PR #50 已把借用人注册、库存搜索和可用性查询、借出、归还与逾期查询接入同一条命令行流程。合并后的版本在 Windows 和 Ubuntu 各通过 101 项测试。

The demo starts with four sample items and uses a seven-day loan period. Inventory, borrowers, and loan history are held in memory for the session. The release draft includes build commands, exact demo inputs, verification results, and the remaining limitations. [M5 release draft / M5 发布草稿](docs/Project5_M5_Release_Draft.md)

演示使用四条样例设备记录和七天借期。库存、借用人与借还记录在当前会话中保存在内存。具体构建命令、演示输入、核验结果与已知限制见 M5 发布草稿。

## Build, run, and test on Windows / Windows 下的构建、运行与测试

Required tools are CMake 3.20 or newer, a compiler supporting C++17, and Ninja. The commands below assume that `cmake`, `ctest`, `ninja`, and the compiler are available in the current terminal's PATH. When using tools bundled with an IDE, configure the terminal environment or use their full executable paths.
所需工具为 CMake 3.20 或更新版本、支持 C++17 的编译器，以及 Ninja。以下命令假定当前终端的 PATH 中能够找到 `cmake`、`ctest`、`ninja` 和编译器。使用 IDE 自带工具时，需要配置终端环境或使用工具的完整路径。

Run these commands in PowerShell from the repository root:
在仓库根目录的 PowerShell 中执行以下命令：

```powershell
$cs410BuildDir = Join-Path $env:TEMP "cs410-equipment-lending-build"
cmake -S . -B "$cs410BuildDir" -G Ninja -DBUILD_TESTING=ON
cmake --build "$cs410BuildDir"
& "$cs410BuildDir\equipment_lending.exe"
ctest --test-dir "$cs410BuildDir" --output-on-failure --no-tests=error
```

At the main menu, choose 1 to search, 2 to view availability, 3 to register a borrower, 4 to check out, 5 to return, 6 to list overdue loans, or 0 to exit. Checkout prints the loan ID and due date. Return asks for the asset tag, that loan ID, the date, and the condition. A damaged return also asks for a description.

主菜单的 1–6 依次是搜索、查询可用性、注册借用人、借出、归还、查看逾期，输入 0 退出。借出会显示借用编号与到期日。归还需输入资产编号、对应借用编号、日期和设备状况。损坏归还还须填写描述。

The CTest suite covers search, availability, borrower registration, and the full checkout and return flow, including rejected operations. [M5 end-to-end test](tests/lending_flow_cli.cmake)

CTest 覆盖搜索、设备可用性、借用人注册以及完整借还流程，也验证请求被拒绝后的状态。

## Continuous integration / 持续集成

[CMake CI](.github/workflows/ci.yml) runs on pull requests targeting `main` and pushes to `main` or `sprint0/google-test`. After this workflow reaches `main`, it can also be started manually from GitHub Actions.
[CMake CI](.github/workflows/ci.yml) 会在目标为 `main` 的 Pull Request，以及向 `main` 或 `sprint0/google-test` 推送时运行。工作流合并到 `main` 后，也可以在 GitHub Actions 页面手动启动。

Each run checks out a fresh copy on an Ubuntu runner, configures CMake with `BUILD_TESTING=ON`, builds the application and test executable, and runs all registered CTest tests. GoogleTest is downloaded during configuration. A failed command fails the job; `--no-tests=error` also rejects a run that discovers no tests.
每次运行都会在 Ubuntu 运行环境中检出代码，开启 `BUILD_TESTING` 配置 CMake，编译主程序和测试程序，再运行所有已注册的 CTest 测试。配置时会下载 GoogleTest。任一步骤失败都会使检查失败；`--no-tests=error` 也会将未发现任何测试视为失败。

Open the PR's **Checks** tab or the repository's **Actions** tab to inspect the configure, build, and test logs. CI verifies the current code and tests; a teammate's approving review is still required before merging into `main`.
可在 PR 的 **Checks** 或仓库的 **Actions** 页面查看配置、编译和测试日志。CI 验证当前代码和测试；合并到 `main` 前仍需队友正式批准。

## Contribution workflow / 协作流程

Start an issue-specific branch from the latest `main`, commit and push the changes, and open a pull request for teammate review before merging. Link the relevant issue and describe validation in the PR. Keep merged branches as instructed in the Sprint 0 class session.
从最新的 `main` 创建对应任务的分支，提交并推送修改，然后创建 Pull Request，经队友评审后再合并。在 PR 中关联任务并说明验证结果，按照 Sprint 0 课堂要求保留已合并的分支。

## Contributing
See [Coding Conventions](docs/CODING_CONVENTIONS.md) before opening a PR.
