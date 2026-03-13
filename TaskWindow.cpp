#include "TaskWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

static const char *kPageBg     = "#0D0F18";
static const char *kWhite      = "#FFFFFF";
static const char *kGray       = "#D8D8D8";
static const char *kCyan       = "#08CFFF";
static const char *kTeal       = "#70F1D5";
static const char *kStatusBg   = "rgba(0,0,0,0.27)";
static const char *kRowBg      = "rgba(255,255,255,0.1)";
static const char *kFontBold   = "MiSans, PingFang SC, Microsoft YaHei";
static const char *kFontNormal = "MiSans, PingFang SC, Microsoft YaHei";

TaskWindow::TaskWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Task任务管理");
    setFixedSize(1280, 720);
    setStyleSheet(QString("QWidget#TaskWindow { background-color: %1; }").arg(kPageBg));
    setObjectName("TaskWindow");
    setupUi();
}

void TaskWindow::setupUi()
{
    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    QWidget *content = new QWidget;
    {
        QVBoxLayout *vl = new QVBoxLayout(content);
        vl->setContentsMargins(30, 30, 30, 0);
        vl->setSpacing(0);

        vl->addWidget(createHeader());    // h=42
        vl->addSpacing(24);               // gap to title: 96-72=24
        vl->addWidget(createTitleBar());  // h=42
        vl->addSpacing(24);               // gap to list: 162-138=24
        vl->addWidget(createTaskList());  // h=350
        vl->addStretch();
    }
    root->addWidget(content, 1);
    root->addWidget(createBottomBar());   // h=72, 全宽
}

// ══════════════════════════════════════════════════════════════════════════════
//  顶部状态栏（共用）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *TaskWindow::createHeader()
{
    QWidget *w = new QWidget;
    w->setFixedHeight(42);
    QHBoxLayout *hbox = new QHBoxLayout(w);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(0);

    QLabel *avatar = new QLabel;
    avatar->setFixedSize(34, 34);
    avatar->setStyleSheet(QString("background-color:%1; border-radius:17px;").arg(kGray));
    hbox->addWidget(avatar, 0, Qt::AlignVCenter);

    hbox->addSpacing(21);
    QLabel *nodeName = new QLabel("SYS-NODE-01");
    nodeName->setFixedSize(230, 42);
    nodeName->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:32px; font-weight:700;")
            .arg(kWhite).arg(kFontBold));
    hbox->addWidget(nodeName, 0, Qt::AlignVCenter);

    hbox->addSpacing(20);
    QLabel *dateTime = new QLabel("2026-03-03    19:04:34");
    dateTime->setFixedSize(307, 39);
    dateTime->setStyleSheet(
        QString("color:rgba(255,255,255,0.5); font-family:'%1'; font-size:30px;")
            .arg(kFontNormal));
    hbox->addWidget(dateTime, 0, Qt::AlignVCenter);

    hbox->addStretch();

    // 状态胶囊
    QFrame *statusPill = new QFrame;
    statusPill->setObjectName("statusPillT");
    statusPill->setFixedSize(100, 40);
    statusPill->setStyleSheet(
        QString("#statusPillT { background-color:%1; border-radius:20px; }").arg(kStatusBg));
    {
        QHBoxLayout *pl = new QHBoxLayout(statusPill);
        pl->setContentsMargins(10, 0, 10, 0);
        pl->setSpacing(6);
        QLabel *dot = new QLabel;
        dot->setFixedSize(10, 10);
        dot->setStyleSheet(QString("background-color:%1; border-radius:5px;").arg(kTeal));
        pl->addWidget(dot, 0, Qt::AlignVCenter);
        QLabel *statusText = new QLabel("待机中");
        statusText->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:20px;")
                .arg(kTeal).arg(kFontNormal));
        pl->addWidget(statusText, 0, Qt::AlignVCenter);
    }
    hbox->addWidget(statusPill, 0, Qt::AlignVCenter);

    // WiFi
    hbox->addSpacing(25);
    QFrame *wifi = new QFrame;
    wifi->setObjectName("wifiT");
    wifi->setFixedSize(34, 25);
    wifi->setStyleSheet("#wifiT { background-color:#FFFFFF; }");
    {
        QVBoxLayout *wl = new QVBoxLayout(wifi);
        wl->setContentsMargins(0, 0, 0, 0);
        wl->setSpacing(2);
        QFrame *b1 = new QFrame; b1->setFixedSize(22, 8);
        b1->setStyleSheet("background-color:#0D0F18; border-radius:3px;");
        QFrame *b2 = new QFrame; b2->setFixedSize(10, 7);
        b2->setStyleSheet("background-color:#0D0F18; border-radius:2px;");
        wl->addWidget(b1, 0, Qt::AlignHCenter);
        wl->addWidget(b2, 0, Qt::AlignHCenter);
    }
    hbox->addWidget(wifi, 0, Qt::AlignVCenter);

    // 电池
    hbox->addSpacing(21);
    QFrame *battery = new QFrame;
    battery->setObjectName("battT");
    battery->setFixedSize(34, 21);
    battery->setStyleSheet("#battT { border:2px solid rgba(255,255,255,0.9); }");
    {
        QHBoxLayout *bl = new QHBoxLayout(battery);
        bl->setContentsMargins(3, 3, 3, 3);
        QFrame *fill = new QFrame;
        fill->setFixedSize(16, 14);
        fill->setStyleSheet("background-color:#FFFFFF; border:none;");
        bl->addWidget(fill, 0, Qt::AlignLeft | Qt::AlignVCenter);
    }
    hbox->addWidget(battery, 0, Qt::AlignVCenter);

    hbox->addSpacing(3);
    QFrame *tip = new QFrame;
    tip->setFixedSize(3, 9);
    tip->setStyleSheet("background-color:rgba(255,255,255,0.9);");
    hbox->addWidget(tip, 0, Qt::AlignVCenter);

    hbox->addSpacing(9);
    QLabel *pct = new QLabel("45%");
    pct->setFixedSize(53, 33);
    pct->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:24px; font-weight:500;")
            .arg(kWhite).arg(kFontNormal));
    hbox->addWidget(pct, 0, Qt::AlignVCenter);

    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  标题栏：[cyan dot] Task任务管理
// ══════════════════════════════════════════════════════════════════════════════
QWidget *TaskWindow::createTitleBar()
{
    QWidget *w = new QWidget;
    w->setFixedHeight(42);
    QHBoxLayout *hbox = new QHBoxLayout(w);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(13);

    QFrame *dot = new QFrame;
    dot->setFixedSize(10, 20);
    dot->setStyleSheet(QString("background-color:%1; border-radius:5px;").arg(kCyan));
    hbox->addWidget(dot, 0, Qt::AlignVCenter);

    QLabel *title = new QLabel("Task任务管理");
    title->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:32px;")
            .arg(kWhite).arg(kFontNormal));
    hbox->addWidget(title, 0, Qt::AlignVCenter);

    hbox->addStretch();
    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  任务列表（3 行）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *TaskWindow::createTaskList()
{
    QWidget *w = new QWidget;
    w->setFixedHeight(350);
    w->setStyleSheet("background:transparent;");
    w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    QVBoxLayout *vl = new QVBoxLayout(w);
    vl->setContentsMargins(0, 0, 0, 0);
    vl->setSpacing(10);

    vl->addWidget(createTaskRow("拿起杯子", 200, 800));
    vl->addWidget(createTaskRow("扔垃圾",   200, 800));
    vl->addWidget(createTaskRow("撤布草",   200, 800));
    vl->addStretch();

    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  单个任务行（h=110）
// ══════════════════════════════════════════════════════════════════════════════
QFrame *TaskWindow::createTaskRow(const QString &name, int current, int total)
{
    QFrame *row = new QFrame;
    row->setObjectName("taskRow");
    row->setFixedHeight(110);
    row->setStyleSheet(
        QString("#taskRow { background-color:%1; border-radius:20px; border:none; }").arg(kRowBg));
    row->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    QHBoxLayout *hbox = new QHBoxLayout(row);
    hbox->setContentsMargins(19, 0, 33, 0);
    hbox->setSpacing(0);

    // ── 文件夹图标（72×72）──────────────────────────────────────────────────
    QFrame *iconBox = new QFrame;
    iconBox->setObjectName("iconBox");
    iconBox->setFixedSize(72, 72);
    iconBox->setStyleSheet(
        "#iconBox { background-color:rgba(255,255,255,0.12); border-radius:10px; border:none; }");
    {
        // 文件夹本体（30×27），定位在 iconBox 内 (21, 23)
        QWidget *folder = new QWidget(iconBox);
        folder->setGeometry(21, 23, 30, 27);
        folder->setStyleSheet("background:transparent;");

        // 上方标签页（25×9，浅黄）
        QFrame *tab = new QFrame(folder);
        tab->setGeometry(2, 0, 25, 9);
        tab->setStyleSheet(
            "background-color:rgba(251,236,194,1); border-radius:2px; border:none;");

        // 主体（30×20，黄色渐变）
        QFrame *body = new QFrame(folder);
        body->setGeometry(0, 7, 30, 20);
        body->setStyleSheet(
            "background-color: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
            "  stop:0 rgba(249,220,145,1),"
            "  stop:1 rgba(249,216,103,1));"
            "border-radius:3px; border:none;");
    }
    hbox->addWidget(iconBox, 0, Qt::AlignVCenter);

    // ── 任务名 + 进度条 ─────────────────────────────────────────────────────
    hbox->addSpacing(23);

    QWidget *textArea = new QWidget;
    textArea->setStyleSheet("background:transparent;");
    textArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    {
        QVBoxLayout *vl = new QVBoxLayout(textArea);
        vl->setContentsMargins(0, 0, 0, 0);
        vl->setSpacing(0);

        // 任务名（28px，bold）
        QLabel *taskName = new QLabel(name);
        taskName->setFixedHeight(37);
        taskName->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:28px; font-weight:700;")
                .arg(kWhite).arg(kFontBold));
        vl->addWidget(taskName);

        vl->addSpacing(18);

        // 进度条背景（7px 高）
        QFrame *progressBg = new QFrame;
        progressBg->setObjectName("progressBg");
        progressBg->setFixedHeight(7);
        progressBg->setStyleSheet(
            "#progressBg { background-color:rgba(216,216,216,1); border-radius:4px; border:none; }");
        progressBg->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        {
            // 进度填充（蓝色渐变）：890px 总宽 × 比例
            int fillW = (total > 0) ? (890 * current / total) : 0;
            QFrame *progressFill = new QFrame(progressBg);
            progressFill->setObjectName("progressFill");
            progressFill->setGeometry(0, 0, fillW, 7);
            progressFill->setStyleSheet(
                "#progressFill {"
                "  background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
                "    stop:0 rgba(106,177,234,1),"
                "    stop:1 rgba(79,159,234,1));"
                "  border-radius:4px; border:none;"
                "}");
        }
        vl->addWidget(progressBg);
    }
    hbox->addWidget(textArea, 1, Qt::AlignVCenter);

    // ── 计数（200/800，白色 20px，底部对齐）─────────────────────────────────
    hbox->addSpacing(13);
    QLabel *countLabel = new QLabel(QString("%1/%2").arg(current).arg(total));
    countLabel->setFixedSize(82, 27);
    countLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    countLabel->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:20px;")
            .arg(kWhite).arg(kFontNormal));
    hbox->addWidget(countLabel, 0, Qt::AlignBottom);

    // ── 箭头按钮（圆圈，44×44）──────────────────────────────────────────────
    hbox->addSpacing(48);
    QFrame *arrowBtn = new QFrame;
    arrowBtn->setObjectName("arrowBtn");
    arrowBtn->setFixedSize(44, 44);
    arrowBtn->setStyleSheet(
        "#arrowBtn {"
        "  border:2px solid rgba(255,255,255,0.3);"
        "  border-radius:22px;"
        "  background-color:transparent;"
        "}");
    {
        QHBoxLayout *al = new QHBoxLayout(arrowBtn);
        al->setContentsMargins(0, 0, 0, 0);
        QLabel *arrow = new QLabel("→");
        arrow->setAlignment(Qt::AlignCenter);
        arrow->setStyleSheet("color:rgba(255,255,255,0.5); font-size:18px; background:transparent;");
        al->addWidget(arrow);
    }
    hbox->addWidget(arrowBtn, 0, Qt::AlignVCenter);

    return row;
}

// ══════════════════════════════════════════════════════════════════════════════
//  底部状态栏（全宽 1280 × 72）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *TaskWindow::createBottomBar()
{
    QFrame *bar = new QFrame;
    bar->setObjectName("bottomBarT");
    bar->setFixedHeight(72);
    bar->setStyleSheet(
        "#bottomBarT { background-color:rgba(0,0,0,0.4); border:none; }");

    QHBoxLayout *hbox = new QHBoxLayout(bar);
    hbox->setContentsMargins(30, 0, 30, 0);
    hbox->setSpacing(0);

    // "已选择：1个"（teal rgba(108,233,206,1)）
    QLabel *selected = new QLabel("已选择：1个");
    selected->setStyleSheet(
        QString("color:rgba(108,233,206,1); font-family:'%1'; font-size:24px;")
            .arg(kFontNormal));
    hbox->addWidget(selected, 0, Qt::AlignVCenter);

    hbox->addStretch();

    // "存储：5.2GB/40GB"（灰色"存储：" + teal 数值）
    QLabel *storageLabel = new QLabel("存储：");
    storageLabel->setStyleSheet(
        QString("color:rgba(187,187,187,1); font-family:'%1'; font-size:24px;")
            .arg(kFontNormal));
    hbox->addWidget(storageLabel, 0, Qt::AlignVCenter);

    QLabel *storageVal = new QLabel("5.2GB/40GB");
    storageVal->setStyleSheet(
        QString("color:rgba(108,233,206,1); font-family:'%1'; font-size:24px;")
            .arg(kFontNormal));
    hbox->addWidget(storageVal, 0, Qt::AlignVCenter);

    return bar;
}
