#pragma once

#include <QWidget>
#include <QFrame>
#include <QLabel>

class FileUploadWindow : public QWidget
{
    Q_OBJECT

public:
    explicit FileUploadWindow(QWidget *parent = nullptr);

private:
    void setupUi();
    QWidget *createHeader();
    QWidget *createTaskBar();
    QWidget *createFilterTabs();
    QWidget *createFileList();
    QFrame  *createFileRow(int index,
                           const QString &filename,
                           const QString &camera,
                           const QString &size,
                           const QString &status,   // "已上传" | "待上传" | "上传中"
                           bool selected);
    QWidget *createBottomBar();
};
