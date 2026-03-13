#pragma once

#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QScrollArea>

class SettingsWindow : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsWindow(QWidget *parent = nullptr);

private:
    void setupUi();
    QWidget *createHeader();
    QWidget *createTitleBar();
    QWidget *createMenuList();
    QFrame  *createMenuItem(const QString &iconText,
                            const QString &iconColor,
                            const QString &title,
                            const QString &subtitle);
};
