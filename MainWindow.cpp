#include "MainWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

static const char *kPageBg      = "#0D0F18";
static const char *kCardBg      = "#2D2F39";
static const char *kCardBorder  = "rgba(96,102,110,0.57)";
static const char *kTeal        = "#70F1D5";
static const char *kWhite       = "#FFFFFF";
static const char *kGray        = "#D8D8D8";
static const char *kStatusBg    = "rgba(0,0,0,0.27)";
static const char *kBtnTextColor= "#2D2F39";
static const char *kFontBold    = "MiSans, PingFang SC, Microsoft YaHei";
static const char *kFontNormal  = "MiSans, PingFang SC, Microsoft YaHei";

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("SYS-NODE-01");
    setFixedSize(1280, 720);
    setStyleSheet(QString("QWidget#MainWindow { background-color: %1; }").arg(kPageBg));
    setObjectName("MainWindow");
    setupUi();
}

void MainWindow::setupUi()
{
    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(30, 30, 29, 30);
    root->setSpacing(30);

    root->addWidget(createHeader());
    root->addWidget(createContentCard());
    root->addStretch();
}

// ══════════════════════════════════════════════════════════════════════════════
//  头部状态栏
// ══════════════════════════════════════════════════════════════════════════════
QWidget *MainWindow::createHeader()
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
    statusPill->setObjectName("statusPill");
    statusPill->setFixedSize(100, 40);
    statusPill->setStyleSheet(
        QString("#statusPill { background-color:%1; border-radius:20px; }").arg(kStatusBg));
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
    wifi->setObjectName("wifiM");
    wifi->setFixedSize(34, 25);
    wifi->setStyleSheet("#wifiM { background-color:#FFFFFF; }");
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
    battery->setObjectName("battM");
    battery->setFixedSize(34, 21);
    battery->setStyleSheet("#battM { border:2px solid rgba(255,255,255,0.9); }");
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
    QFrame *batteryTip = new QFrame;
    batteryTip->setFixedSize(3, 9);
    batteryTip->setStyleSheet("background-color:rgba(255,255,255,0.9);");
    hbox->addWidget(batteryTip, 0, Qt::AlignVCenter);

    hbox->addSpacing(9);
    QLabel *batteryPct = new QLabel("45%");
    batteryPct->setFixedSize(53, 33);
    batteryPct->setStyleSheet(
        QString("color:%1; font-family:'%2'; font-size:24px; font-weight:500;")
            .arg(kWhite).arg(kFontNormal));
    hbox->addWidget(batteryPct, 0, Qt::AlignVCenter);

    return w;
}

// ══════════════════════════════════════════════════════════════════════════════
//  主内容卡片（1220 × 588）
// ══════════════════════════════════════════════════════════════════════════════
QFrame *MainWindow::createContentCard()
{
    QFrame *card = new QFrame;
    card->setObjectName("contentCard");
    card->setFixedSize(1220, 588);
    card->setStyleSheet(
        QString("#contentCard {"
                "  background-color:%1;"
                "  border-radius:20px;"
                "  border:1px solid %2;"
                "}")
            .arg(kCardBg).arg(kCardBorder));

    QVBoxLayout *vl = new QVBoxLayout(card);
    vl->setContentsMargins(0, 20, 20, 30);
    vl->setSpacing(0);

    // ── 设置按钮（右对齐，80×163，margin-top=0）
    QFrame *settingsBtn = new QFrame;
    settingsBtn->setObjectName("settingsBtn");
    settingsBtn->setFixedSize(163, 80);
    settingsBtn->setStyleSheet(
        "#settingsBtn {"
        "  background-color: rgba(255,255,255,0.09);"
        "  border-radius: 15px;"
        "  border: 1px solid rgba(255,255,255,0.42);"
        "}");
    {
        QHBoxLayout *hl = new QHBoxLayout(settingsBtn);
        hl->setContentsMargins(30, 0, 0, 0);
        hl->setSpacing(17);

        QFrame *iconArea = new QFrame;
        iconArea->setObjectName("iconArea");
        iconArea->setFixedSize(35, 37);
        iconArea->setStyleSheet(
            "#iconArea { background-color:#FFFFFF; border:none; border-radius:3px; }");
        {
            QLabel *gear = new QLabel("⚙", iconArea);
            gear->setGeometry(0, 0, 35, 37);
            gear->setAlignment(Qt::AlignCenter);
            gear->setStyleSheet(
                QString("color:%1; font-size:22px; background:transparent; border:none;")
                    .arg(kCardBg));
        }
        hl->addWidget(iconArea, 0, Qt::AlignVCenter);

        QLabel *settingsText = new QLabel("设置");
        settingsText->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:28px; background:transparent; border:none;")
                .arg(kWhite).arg(kFontNormal));
        hl->addWidget(settingsText, 0, Qt::AlignVCenter);
    }

    QHBoxLayout *settingsRow = new QHBoxLayout;
    settingsRow->setContentsMargins(0, 0, 0, 0);
    settingsRow->addStretch();
    settingsRow->addWidget(settingsBtn);
    vl->addLayout(settingsRow);

    // ── 中心文本组（居中，margin-top=11）
    vl->addSpacing(11);

    QWidget *centerGroup = new QWidget;
    centerGroup->setStyleSheet("background:transparent;");
    {
        QVBoxLayout *cvl = new QVBoxLayout(centerGroup);
        cvl->setContentsMargins(0, 0, 0, 0);
        cvl->setSpacing(0);

        QLabel *stateText = new QLabel("待机中");
        stateText->setFixedHeight(66);
        stateText->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        stateText->setContentsMargins(140, 0, 0, 0);
        stateText->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:50px; font-weight:500;")
                .arg(kTeal).arg(kFontBold));
        cvl->addWidget(stateText);

        cvl->addSpacing(7);
        QLabel *timer = new QLabel("00:00:00");
        timer->setFixedHeight(132);
        timer->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        timer->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:100px;")
                .arg(kWhite).arg(kFontNormal));
        cvl->addWidget(timer);

        cvl->addSpacing(20);
        QLabel *taskText = new QLabel("未选择任务");
        taskText->setFixedHeight(39);
        taskText->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        taskText->setContentsMargins(140, 0, 0, 0);
        taskText->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:30px;")
                .arg(kTeal).arg(kFontNormal));
        cvl->addWidget(taskText);
    }

    QHBoxLayout *centerRow = new QHBoxLayout;
    centerRow->setContentsMargins(0, 0, 0, 0);
    centerRow->addStretch();
    centerRow->addWidget(centerGroup);
    centerRow->addStretch();
    vl->addLayout(centerRow);

    // ── 开始采集按钮（居中，margin-top=30）
    vl->addSpacing(30);

    QFrame *startBtn = new QFrame;
    startBtn->setObjectName("startBtn");
    startBtn->setFixedSize(210, 72);
    startBtn->setStyleSheet(
        "#startBtn {"
        "  background-color: qlineargradient("
        "    x1:0, y1:0, x2:0.04, y2:1,"
        "    stop:0 rgba(110,237,216,1),"
        "    stop:1 rgba(87,191,240,1)"
        "  );"
        "  border-radius:12px; border:none;"
        "}");
    {
        QHBoxLayout *bl = new QHBoxLayout(startBtn);
        bl->setContentsMargins(26, 19, 23, 0);
        bl->setSpacing(8);
        QLabel *plusIcon = new QLabel("+");
        plusIcon->setFixedSize(33, 33);
        plusIcon->setAlignment(Qt::AlignCenter);
        plusIcon->setStyleSheet(
            QString("color:%1; background-color:%2;"
                    "border-radius:16px; font-size:20px; font-weight:700; border:none;")
                .arg(kWhite).arg(kCardBg));
        bl->addWidget(plusIcon, 0, Qt::AlignVCenter);
        QLabel *btnText = new QLabel("开始采集");
        btnText->setFixedSize(120, 39);
        btnText->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        btnText->setStyleSheet(
            QString("color:%1; font-family:'%2'; font-size:30px; font-weight:500;"
                    "background:transparent; border:none;")
                .arg(kBtnTextColor).arg(kFontBold));
        bl->addWidget(btnText, 0, Qt::AlignVCenter);
    }

    QHBoxLayout *btnRow = new QHBoxLayout;
    btnRow->setContentsMargins(0, 0, 0, 0);
    btnRow->addStretch();
    btnRow->addWidget(startBtn);
    btnRow->addStretch();
    vl->addLayout(btnRow);

    vl->addStretch();
    return card;
}
