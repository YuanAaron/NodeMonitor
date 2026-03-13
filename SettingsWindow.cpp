#include "SettingsWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>

static const char *kPageBg     = "#0D0F18";
static const char *kWhite      = "#FFFFFF";
static const char *kGray       = "#D8D8D8";
static const char *kCyan       = "#08CFFF";
static const char *kStatusBg   = "rgba(0,0,0,0.27)";
static const char *kTeal       = "#70F1D5";
static const char *kSubtitle   = "rgba(187,187,187,1)";
static const char *kRowBg      = "rgba(255,255,255,0.1)";
static const char *kFontBold   = "MiSans, PingFang SC, Microsoft YaHei";
static const char *kFontNormal = "MiSans, PingFang SC, Microsoft YaHei";

static const char *kColorWifi   = "rgba(12,156,254,1)";
static const char *kColor5G     = "rgba(123,120,238,1)";
static const char *kColorTask   = "rgba(147,169,185,1)";
static const char *kColorOTA    = "rgba(254,191,67,1)";
static const char *kColorCalib  = "rgba(12,156,254,1)";
static const char *kColorBind   = "rgba(5,215,114,1)";
static const char *kColorAbout  = "rgba(255,111,68,1)";
static const char *kColorFault  = "rgba(247,203,69,1)";
static const char *kColorCamera = "rgba(68,200,255,1)";

SettingsWindow::SettingsWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("设置");
    setFixedSize(1280, 720);
    setStyleSheet(QString("QWidget#SettingsWindow { background-color: %1; }").arg(kPageBg));
    setObjectName("SettingsWindow");
    setupUi();
}

void SettingsWindow::setupUi()
{
    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(30, 30, 30, 0);
    root->setSpacing(0);

    root->addWidget(createHeader());    // h=42
    root->addSpacing(24);               // gap: 96-72=24
    root->addWidget(createTitleBar()); // h=42
    root->addSpacing(20);               // gap: 158-138=20

    QScrollArea *scroll = new QScrollArea;
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet("QScrollArea { background:transparent; border:none; }");
    scroll->setWidget(createMenuList());
    scroll->setWidgetResizable(true);
    root->addWidget(scroll, 1);
}

// ══════════════════════════════════════════════════════════════════════════════
//  头部状态栏
// ══════════════════════════════════════════════════════════════════════════════
QWidget *SettingsWindow::createHeader()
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
    statusPill->setObjectName("statusPillS");
    statusPill->setFixedSize(100, 40);
    statusPill->setStyleSheet(
        QString("#statusPillS { background-color:%1; border-radius:20px; }").arg(kStatusBg));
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
    wifi->setObjectName("wifiS");
    wifi->setFixedSize(34, 25);
    wifi->setStyleSheet("#wifiS { background-color:#FFFFFF; }");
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
    battery->setObjectName("battS");
    battery->setFixedSize(34, 21);
    battery->setStyleSheet("#battS { border:2px solid rgba(255,255,255,0.9); }");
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
//  标题栏（h=42）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *SettingsWindow::createTitleBar()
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

    QLabel *title = new QLabel("设置");
    title->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:32px;")
            .arg(kWhite).arg(kFontNormal));
    hbox->addWidget(title, 0, Qt::AlignVCenter);

    hbox->addStretch();
    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  菜单列表（9 行，可滚动）
// ══════════════════════════════════════════════════════════════════════════════
QWidget *SettingsWindow::createMenuList()
{
    QWidget *w = new QWidget;
    w->setStyleSheet("background:transparent;");
    w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QVBoxLayout *vl = new QVBoxLayout(w);
    vl->setContentsMargins(0, 0, 0, 0);
    vl->setSpacing(10);

    struct ItemDef { const char *icon, *color, *title, *sub; };
    static const ItemDef items[] = {
        { "WiFi", kColorWifi,   "Wi-Fi",    "连接Wi-Fi网络"         },
        { "5G",   kColor5G,     "5G",       "5H网络设置"            },
        { "Task", kColorTask,   "Task",     "采集进度/选择/更新"     },
        { "OTA",  kColorOTA,    "OTA",      "云端升级/强制升级"      },
        { "标定", kColorCalib,  "设备标定", "相机/编码/通信/补光灯"  },
        { "绑定", kColorBind,   "身份绑定", "扫码绑定解除绑定"       },
        { "关于", kColorAbout,  "关于",     "设备编号/版本/恢复出厂" },
        { "故障", kColorFault,  "故障列表", "查看历史故障记录"       },
        { "视频", kColorCamera, "视频监控", "实时视频预览/画面调整"  },
    };

    for (const auto &item : items)
        vl->addWidget(createMenuItem(item.icon, item.color, item.title, item.sub));

    vl->addStretch();
    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  单个菜单行（h=110）
// ══════════════════════════════════════════════════════════════════════════════
QFrame *SettingsWindow::createMenuItem(const QString &iconText,
                                       const QString &iconColor,
                                       const QString &title,
                                       const QString &subtitle)
{
    QFrame *row = new QFrame;
    row->setObjectName("menuRow");
    row->setFixedHeight(110);
    row->setStyleSheet(
        QString("#menuRow { background-color:%1; border-radius:20px; border:none; }").arg(kRowBg));

    QHBoxLayout *hbox = new QHBoxLayout(row);
    hbox->setContentsMargins(50, 0, 30, 0);
    hbox->setSpacing(0);

    // 图标（42×42，border-radius:10）
    QFrame *iconBg = new QFrame;
    iconBg->setObjectName("iconBg");
    iconBg->setFixedSize(42, 42);
    iconBg->setStyleSheet(
        QString("#iconBg { background-color:%1; border-radius:10px; border:none; }").arg(iconColor));
    {
        QHBoxLayout *il = new QHBoxLayout(iconBg);
        il->setContentsMargins(0, 0, 0, 0);
        QLabel *lbl = new QLabel(iconText);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:14px; font-weight:700;"
                    "background:transparent; border:none;").arg(kWhite).arg(kFontBold));
        il->addWidget(lbl);
    }
    hbox->addWidget(iconBg, 0, Qt::AlignVCenter);

    // 文字（title + subtitle）
    hbox->addSpacing(25);
    QWidget *textArea = new QWidget;
    textArea->setStyleSheet("background:transparent;");
    {
        QVBoxLayout *vl = new QVBoxLayout(textArea);
        vl->setContentsMargins(0, 0, 0, 0);
        vl->setSpacing(4);
        QLabel *titleLbl = new QLabel(title);
        titleLbl->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:25px;")
                .arg(kWhite).arg(kFontNormal));
        vl->addWidget(titleLbl);
        QLabel *subLbl = new QLabel(subtitle);
        subLbl->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:20px;")
                .arg(kSubtitle).arg(kFontNormal));
        vl->addWidget(subLbl);
    }
    hbox->addWidget(textArea, 1, Qt::AlignVCenter);

    // 右箭头
    QLabel *arrow = new QLabel("›");
    arrow->setFixedSize(30, 42);
    arrow->setAlignment(Qt::AlignCenter);
    arrow->setStyleSheet("color:rgba(255,255,255,0.3); font-size:28px; background:transparent;");
    hbox->addWidget(arrow, 0, Qt::AlignVCenter);

    return row;
}
