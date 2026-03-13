#include <QApplication>
#include "MainWindow.h"
#include "FileUploadWindow.h"
#include "SettingsWindow.h"
#include "TaskWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setFont(QFont("MiSans, PingFang SC, Microsoft YaHei", 12));

    TaskWindow w;
    w.show();

    return app.exec();
}
