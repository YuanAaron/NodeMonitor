#pragma once

#include <QWidget>
#include <QFrame>
#include <QLabel>

class TaskWindow : public QWidget
{
    Q_OBJECT

public:
    explicit TaskWindow(QWidget *parent = nullptr);

private:
    void setupUi();
    QWidget *createHeader();
    QWidget *createTitleBar();
    QWidget *createTaskList();
    QFrame  *createTaskRow(const QString &name, int current, int total);
    QWidget *createBottomBar();
};
