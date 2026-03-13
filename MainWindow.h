#pragma once

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void setupUi();
    QWidget *createHeader();
    QFrame  *createContentCard();
};
