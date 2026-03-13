# NodeMonitor Qt Project

## 技术栈
- Qt5 Widgets + C++17，`qmake` 构建
- 纯代码布局，不使用 Qt Designer（无 .ui 文件）
- 布局尽量使用 `QHBoxLayout` / `QVBoxLayout`，少用或不用绝对定位`setGeometry(x, y, w, h)`

## 窗口规范
- 固定尺寸 1280×720，`setFixedSize(1280, 720)`
- 背景色通过 `setObjectName` + `#id { background-color: ... }` 设置
- 每个页面独立 `.h` / `.cpp`，新增后同步更新 `NodeMonitor.pro`

## 共用颜色常量
```
kPageBg     = "#0D0F18"                  // 页面背景
kCardBg     = "#2D2F39"                  // 卡片/按钮文字色
kTeal       = "#70F1D5"                  // 主青色（按钮、激活态、状态点）
kCyan       = "#08CFFF"                  // 标题竖条、任务状态点
kWhite      = "#FFFFFF"
kGray       = "#D8D8D8"                  // 头像圆点
kStatusBg   = "rgba(0,0,0,0.27)"         // 状态胶囊背景
kSubtitle   = "rgba(187,187,187,1)"      // 副标题灰色
kFontBold   = "MiSans, PingFang SC, Microsoft YaHei"
kFontNormal = "MiSans, PingFang SC, Microsoft YaHei"
```

## 重要规范：避免 QFrame 样式级联
`QFrame { }` 会向下级联到所有子 QFrame，必须用 objectName 限定作用域：
```cpp
frame->setObjectName("myFrame");
frame->setStyleSheet("#myFrame { background-color: ...; border-radius: 20px; }");
```

## 顶部状态栏（所有页面复用）
位置：`setGeometry(30, 30, 1221, 42)`，内容固定：
- 头像圆点（34×34，`#D8D8D8`，50% 圆）
- 节点名 "SYS-NODE-01"（白色，32px bold，margin-left:21）
- 日期时间（rgba(255,255,255,0.5)，30px，margin-left:20）
- 状态胶囊（100×40，`rgba(0,0,0,0.27)`，r=20，含青色点 + "待机中"）
- WiFi 图标（白色矩形简化，margin-left:25）
- 电池框（34×21，border:2px solid rgba(255,255,255,0.9)，margin-left:21）
- 电量 "45%"（白色，24px，margin-left:12）

## 已有页面
| 类名               | 文件                    | 蓝湖画框      | 说明         |
|--------------------|-------------------------|---------------|--------------|
| MainWindow         | MainWindow.h/.cpp       | 画框备份      | 待机主页     |
| FileUploadWindow   | FileUploadWindow.h/.cpp | 画框备份 7    | 文件上传管理 |
| SettingsWindow     | SettingsWindow.h/.cpp   | 画框备份 6    | 设置列表     |

## 读取蓝湖设计稿流程
1. 用 Playwright MCP 打开蓝湖链接
2. 点击"代码"tab，从 URL 参数中提取 `ddsUrl`，获取其中的 `version_id`
3. 直接导航到 `https://dds.lanhuapp.com/#/?version_id=<id>...`
4. 用以下 JS 提取完整 CSS（绕过虚拟滚动限制）：
   ```js
   document.querySelectorAll('.CodeMirror')[1].CodeMirror.getValue()
   // [0] = HTML，[1] = index.css
   ```

## CSS → Qt Widgets 映射
| CSS                        | Qt                                      |
|----------------------------|-----------------------------------------|
| `width/height: Npx`        | `setFixedSize(w, h)` 或 `setGeometry`  |
| `margin: t r b l`          | `addSpacing()` 或 `setContentsMargins` |
| `border-radius: Npx`       | stylesheet `border-radius: Npx`         |
| `background-color: rgba()` | stylesheet `background-color: rgba()`   |
| flex-row                   | `QHBoxLayout`                           |
| flex-col                   | `QVBoxLayout`                           |
| `gap: Npx`                 | `setSpacing(N)`                         |
