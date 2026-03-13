#include "FileUploadWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>

static const char *kPageBg     = "#0D0F18";
static const char *kCardBg     = "#2D2F39";
static const char *kTeal       = "#70F1D5";
static const char *kCyan       = "#08CFFF";
static const char *kWhite      = "#FFFFFF";
static const char *kGray       = "#D8D8D8";
static const char *kStatusBg   = "rgba(0,0,0,0.27)";
static const char *kFontBold   = "MiSans, PingFang SC, Microsoft YaHei";
static const char *kFontNormal = "MiSans, PingFang SC, Microsoft YaHei";

FileUploadWindow::FileUploadWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("文件上传管理");
    setFixedSize(1280, 720);
    setStyleSheet(QString("QWidget#FileUploadWindow { background-color: %1; }").arg(kPageBg));
    setObjectName("FileUploadWindow");
    setupUi();
}

void FileUploadWindow::setupUi()
{
    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // 主内容区（含 30px 侧边距）
    QWidget *content = new QWidget;
    {
        QVBoxLayout *vl = new QVBoxLayout(content);
        vl->setContentsMargins(30, 30, 30, 0);
        vl->setSpacing(0);

        vl->addWidget(createHeader());       // h=42
        vl->addSpacing(20);                  // gap to taskBar: 92-72=20
        vl->addWidget(createTaskBar());      // h=50
        vl->addSpacing(16);                  // gap to filterTabs: 158-142=16
        vl->addWidget(createFilterTabs());   // h=44
        vl->addSpacing(24);                  // gap to fileList: 226-202=24
        vl->addWidget(createFileList());     // h=350
        vl->addStretch();
    }
    root->addWidget(content, 1);

    // 底部全宽状态栏（x=0, w=1280，无侧边距）
    root->addWidget(createBottomBar());
}

// ══════════════════════════════════════════════════════════════════════════════
//  头部状态栏
// ══════════════════════════════════════════════════════════════════════════════
QWidget *FileUploadWindow::createHeader()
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

    QFrame *statusPill = new QFrame;
    statusPill->setObjectName("statusPillF");
    statusPill->setFixedSize(100, 40);
    statusPill->setStyleSheet(
        QString("#statusPillF { background-color:%1; border-radius:20px; }").arg(kStatusBg));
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

    hbox->addSpacing(25);
    QFrame *wifi = new QFrame;
    wifi->setObjectName("wifiF");
    wifi->setFixedSize(34, 25);
    wifi->setStyleSheet("#wifiF { background-color:#FFFFFF; }");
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

    hbox->addSpacing(21);
    QFrame *battery = new QFrame;
    battery->setObjectName("battF");
    battery->setFixedSize(34, 21);
    battery->setStyleSheet("#battF { border:2px solid rgba(255,255,255,0.9); }");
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
//  任务栏（h=50）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *FileUploadWindow::createTaskBar()
{
    QWidget *w = new QWidget;
    w->setFixedHeight(50);
    QHBoxLayout *hbox = new QHBoxLayout(w);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(0);

    QFrame *taskDot = new QFrame;
    taskDot->setFixedSize(10, 20);
    taskDot->setStyleSheet(QString("background-color:%1; border-radius:5px;").arg(kCyan));
    hbox->addWidget(taskDot, 0, Qt::AlignVCenter);

    hbox->addSpacing(16);
    QLabel *taskName = new QLabel("拿起杯子");
    taskName->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:32px; font-weight:500;")
            .arg(kWhite).arg(kFontBold));
    hbox->addWidget(taskName, 0, Qt::AlignVCenter);

    hbox->addSpacing(10);
    QLabel *arrow = new QLabel("▼");
    arrow->setStyleSheet(QString("color:%1; font-size:18px;").arg(kWhite));
    hbox->addWidget(arrow, 0, Qt::AlignVCenter);

    hbox->addStretch();

    QFrame *filterBtn = new QFrame;
    filterBtn->setObjectName("filterBtn");
    filterBtn->setFixedSize(110, 50);
    filterBtn->setStyleSheet(
        "#filterBtn { background-color:rgba(255,255,255,0.1); border-radius:12px; border:none; }");
    {
        QHBoxLayout *fl = new QHBoxLayout(filterBtn);
        fl->setContentsMargins(0, 0, 0, 0);
        QLabel *t = new QLabel("筛选");
        t->setAlignment(Qt::AlignCenter);
        t->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:24px; background:transparent;")
                .arg(kWhite).arg(kFontNormal));
        fl->addWidget(t);
    }
    hbox->addWidget(filterBtn, 0, Qt::AlignVCenter);

    hbox->addSpacing(20);

    QFrame *uploadBtn = new QFrame;
    uploadBtn->setObjectName("uploadBtn");
    uploadBtn->setFixedSize(133, 50);
    uploadBtn->setStyleSheet(
        "#uploadBtn { background-color:#70F1D5; border-radius:12px; border:none; }");
    {
        QHBoxLayout *ul = new QHBoxLayout(uploadBtn);
        ul->setContentsMargins(0, 0, 0, 0);
        QLabel *t = new QLabel("上传");
        t->setAlignment(Qt::AlignCenter);
        t->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:24px; font-weight:500; background:transparent;")
                .arg(kCardBg).arg(kFontBold));
        ul->addWidget(t);
    }
    hbox->addWidget(uploadBtn, 0, Qt::AlignVCenter);

    hbox->addSpacing(20);

    QFrame *deleteBtn = new QFrame;
    deleteBtn->setObjectName("deleteBtn");
    deleteBtn->setFixedSize(133, 50);
    deleteBtn->setStyleSheet(
        "#deleteBtn {"
        "  background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "    stop:0 rgba(255,100,100,1), stop:1 rgba(220,50,50,1));"
        "  border-radius:12px; border:none;"
        "}");
    {
        QHBoxLayout *dl = new QHBoxLayout(deleteBtn);
        dl->setContentsMargins(0, 0, 0, 0);
        QLabel *t = new QLabel("删除");
        t->setAlignment(Qt::AlignCenter);
        t->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:24px; font-weight:500; background:transparent;")
                .arg(kWhite).arg(kFontBold));
        dl->addWidget(t);
    }
    hbox->addWidget(deleteBtn, 0, Qt::AlignVCenter);

    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  筛选标签页（h=44）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *FileUploadWindow::createFilterTabs()
{
    QWidget *w = new QWidget;
    w->setFixedHeight(44);
    QHBoxLayout *hbox = new QHBoxLayout(w);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(0);

    auto makeTab = [&](const QString &text, bool active, int width) {
        QFrame *tab = new QFrame;
        tab->setFixedSize(width, 44);
        tab->setStyleSheet("background:transparent; border:none;");
        QVBoxLayout *vl = new QVBoxLayout(tab);
        vl->setContentsMargins(0, 0, 0, 0);
        vl->setSpacing(0);
        QLabel *lbl = new QLabel(text);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:24px; font-weight:%3;")
                .arg(active ? kTeal : "rgba(255,255,255,0.5)")
                .arg(kFontNormal)
                .arg(active ? "500" : "normal"));
        vl->addWidget(lbl);
        QFrame *line = new QFrame;
        line->setFixedSize(width, 3);
        line->setStyleSheet(active
            ? QString("background-color:%1; border:none;").arg(kTeal)
            : "background-color:transparent; border:none;");
        vl->addWidget(line);
        hbox->addWidget(tab);
    };

    makeTab("全部",  true,  90);
    makeTab("未上传", false, 114);
    makeTab("已上传", false, 114);
    hbox->addStretch();
    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  文件列表区（h=350）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *FileUploadWindow::createFileList()
{
    QWidget *w = new QWidget;
    w->setFixedHeight(350);
    w->setStyleSheet("background:transparent;");

    QHBoxLayout *hbox = new QHBoxLayout(w);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(0);

    // 左侧导航条（含顶部偏移 37px）
    QWidget *navWrapper = new QWidget;
    navWrapper->setFixedWidth(50);
    {
        QVBoxLayout *vl = new QVBoxLayout(navWrapper);
        vl->setContentsMargins(0, 37, 14, 0);
        vl->setSpacing(0);
        QFrame *navBar = new QFrame;
        navBar->setObjectName("navBar");
        navBar->setFixedSize(36, 276);
        navBar->setStyleSheet(
            QString("#navBar { background-color:%1; border-radius:12px; border:none; }").arg(kCardBg));
        vl->addWidget(navBar);
        vl->addStretch();
    }
    hbox->addWidget(navWrapper);

    // 文件行列表
    QWidget *rowsWidget = new QWidget;
    rowsWidget->setStyleSheet("background:transparent;");
    {
        QVBoxLayout *vl = new QVBoxLayout(rowsWidget);
        vl->setContentsMargins(0, 0, 0, 0);
        vl->setSpacing(10);
        vl->addWidget(createFileRow(0, "IMG_20260102_143022.MP4", "相机 1", "1.2 GB",  "已上传", true));
        vl->addWidget(createFileRow(1, "IMG_20260102_150511.MP4", "相机 2", "856 MB",  "待上传", false));
        vl->addWidget(createFileRow(2, "IMG_20260102_163847.MP4", "相机 1", "2.1 GB",  "上传中", false));
        vl->addStretch();
    }
    hbox->addWidget(rowsWidget, 1);

    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  单个文件行（h=110）
// ══════════════════════════════════════════════════════════════════════════════
QFrame *FileUploadWindow::createFileRow(int index,
                                        const QString &filename,
                                        const QString &camera,
                                        const QString &size,
                                        const QString &status,
                                        bool selected)
{
    Q_UNUSED(index)

    QFrame *row = new QFrame;
    row->setObjectName("fileRow");
    row->setFixedHeight(110);
    row->setStyleSheet(
        QString("#fileRow {"
                "  background-color: %1;"
                "  border-radius: 12px;"
                "  border: %2;"
                "}")
            .arg(selected ? "rgba(112,241,213,0.08)" : "rgba(45,47,57,0.6)")
            .arg(selected ? "1px solid rgba(112,241,213,0.3)" : "1px solid rgba(96,102,110,0.3)"));

    QHBoxLayout *hbox = new QHBoxLayout(row);
    hbox->setContentsMargins(24, 0, 24, 0);
    hbox->setSpacing(0);

    QFrame *checkbox = new QFrame;
    checkbox->setObjectName("checkbox");
    checkbox->setFixedSize(24, 24);
    checkbox->setStyleSheet(selected
        ? QString("#checkbox { background-color:%1; border-radius:4px; border:none; }").arg(kTeal)
        : "#checkbox { background-color:transparent; border-radius:4px; border:2px solid rgba(255,255,255,0.3); }");
    hbox->addWidget(checkbox, 0, Qt::AlignVCenter);

    hbox->addSpacing(20);
    QFrame *fileIcon = new QFrame;
    fileIcon->setObjectName("fileIcon");
    fileIcon->setFixedSize(60, 60);
    fileIcon->setStyleSheet(
        "#fileIcon { background-color:rgba(255,255,255,0.08); border-radius:8px; border:none; }");
    {
        QVBoxLayout *vl = new QVBoxLayout(fileIcon);
        vl->setContentsMargins(0, 0, 0, 0);
        QLabel *icon = new QLabel("▶");
        icon->setAlignment(Qt::AlignCenter);
        icon->setStyleSheet("color:rgba(255,255,255,0.5); font-size:20px; background:transparent;");
        vl->addWidget(icon);
    }
    hbox->addWidget(fileIcon, 0, Qt::AlignVCenter);

    hbox->addSpacing(16);
    QWidget *fileInfo = new QWidget;
    fileInfo->setStyleSheet("background:transparent;");
    {
        QVBoxLayout *vl = new QVBoxLayout(fileInfo);
        vl->setContentsMargins(0, 0, 0, 0);
        vl->setSpacing(6);
        QLabel *name = new QLabel(filename);
        name->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:24px; font-weight:500;")
                .arg(kWhite).arg(kFontBold));
        vl->addWidget(name);
        QLabel *meta = new QLabel(QString("%1  ·  %2").arg(camera).arg(size));
        meta->setStyleSheet(
            QString("color:rgba(255,255,255,0.5); font-family:'%1'; font-size:20px;")
                .arg(kFontNormal));
        vl->addWidget(meta);
    }
    hbox->addWidget(fileInfo, 1, Qt::AlignVCenter);

    QFrame *badge = new QFrame;
    badge->setObjectName("badge");
    badge->setFixedSize(100, 38);
    QString badgeBg, badgeColor;
    if (status == "已上传")      { badgeBg = "rgba(112,241,213,0.15)"; badgeColor = kTeal; }
    else if (status == "上传中") { badgeBg = "rgba(255,193,7,0.15)";   badgeColor = "#FFC107"; }
    else                         { badgeBg = "rgba(255,255,255,0.08)"; badgeColor = "rgba(255,255,255,0.5)"; }
    badge->setStyleSheet(
        QString("#badge { background-color:%1; border-radius:8px; border:none; }").arg(badgeBg));
    {
        QHBoxLayout *bl = new QHBoxLayout(badge);
        bl->setContentsMargins(0, 0, 0, 0);
        QLabel *lbl = new QLabel(status);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:20px; background:transparent;")
                .arg(badgeColor).arg(kFontNormal));
        bl->addWidget(lbl);
    }
    hbox->addWidget(badge, 0, Qt::AlignVCenter);

    return row;
}

// ══════════════════════════════════════════════════════════════════════════════
//  底部状态栏（全宽 1280 × 72）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *FileUploadWindow::createBottomBar()
{
    QFrame *bar = new QFrame;
    bar->setObjectName("bottomBar");
    bar->setFixedHeight(72);
    bar->setStyleSheet(
        "#bottomBar { background-color:rgba(0,0,0,0.4); border:none; }");

    QHBoxLayout *hbox = new QHBoxLayout(bar);
    hbox->setContentsMargins(30, 0, 30, 0);
    hbox->setSpacing(0);

    QLabel *selected = new QLabel("已选择：1个");
    selected->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:24px; font-weight:500;")
            .arg(kTeal).arg(kFontNormal));
    hbox->addWidget(selected, 0, Qt::AlignVCenter);

    hbox->addSpacing(40);

    QLabel *storage = new QLabel("存储：5.2GB / 40GB");
    storage->setStyleSheet(
        QString("color:rgba(255,255,255,0.6); font-family:'%1'; font-size:24px;")
            .arg(kFontNormal));
    hbox->addWidget(storage, 0, Qt::AlignVCenter);

    hbox->addStretch();
    return bar;
}
