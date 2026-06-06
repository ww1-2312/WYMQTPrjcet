#pragma once

#include <QtWidgets/QWidget>
#include "ui_QtItemtest.h"
#include <qmessagebox>
#include <qlineedit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QMessageBox>
class QtItemtest : public QWidget
{
    Q_OBJECT

public:
    QtItemtest(QWidget *parent = nullptr);
    ~QtItemtest();
signals:
    // true = 开启, false = 停止
    void countdownActiveChanged(bool active);
private slots:
    void beginButton();
    void stopButton();
    void resetButton();
    void onTimeout();
    void onCountdownActiveChanged(bool active);
private:
    Ui::QtItemtestClass ui;
    QLineEdit* line1;
    QTimer* timer;
    QString countTimer;
    QPushButton* beginBot;
    QPushButton* stopBot;
    QPushButton* resetBot;
    int remaining;
};

