# Features Log

## TaskWindow（画框备份 8 — Task任务管理）
**文件：** `TaskWindow.h` / `TaskWindow.cpp`

**页面结构：**
- 顶部状态栏：与其他页面共用（头像、节点名、时间、状态胶囊、WiFi、电池）
- 标题栏：cyan 竖条 + "Task任务管理"（white 32px）
- 任务列表：3 行任务卡片（1220×110，rgba(255,255,255,0.1)，r=20）
  - 文件夹图标（72×72，黄色渐变，含标签页造型）
  - 任务名（28px bold）+ 进度条（灰底蓝填充，高 7px，按 current/total 比例计算宽度）
  - 计数文字（200/800，底部对齐）
  - 圆形箭头按钮（44×44，border circle）
- 底部状态栏：全宽，"已选择：1个"（teal）+ "存储：5.2GB/40GB"

**CMakeLists.txt：** 已添加 `TaskWindow.cpp` / `TaskWindow.h`
