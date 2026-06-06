#include "Timer.h"

QtItemtest::QtItemtest(QWidget *parent)
    : QWidget(parent)
{
    ui.setupUi(this);
    QVBoxLayout* vbox = new QVBoxLayout(this);
    QHBoxLayout* hbox = new QHBoxLayout();

    line1 = new QLineEdit();

    beginBot = new QPushButton(this);
    stopBot = new QPushButton(this);
    resetBot = new QPushButton(this);

    beginBot->setText("开始计时");
    beginBot->setFixedSize(150, 45);

    stopBot->setText("暂停");
    stopBot->setFixedSize(150, 45);

    resetBot->setText("重置");
    resetBot->setFixedSize(150,45);

    hbox->addWidget(beginBot);
    hbox->addWidget(stopBot);
    hbox->addWidget(resetBot);

    // 设置每个按钮的拉伸因子为1，使它们等宽
    hbox->setStretch(0, 1);
    hbox->setStretch(1, 1);
    hbox->setStretch(2, 1);

    vbox->addWidget(line1);
    vbox->addLayout(hbox);

    timer = new QTimer(this);
    timer->setInterval(1000);
    connect(timer, &QTimer::timeout, this, &QtItemtest::onTimeout);

    connect(beginBot, &QPushButton::clicked, this, &QtItemtest::beginButton);
    connect(stopBot, &QPushButton::clicked, this, &QtItemtest::stopButton);
    connect(resetBot, &QPushButton::clicked, this, &QtItemtest::resetButton);
    
    
    connect(this, &QtItemtest::countdownActiveChanged,this, &QtItemtest::onCountdownActiveChanged);
    stopBot->setEnabled(false);
}

QtItemtest::~QtItemtest()
{}
void QtItemtest::beginButton() {
    bool ok;
    int value = line1->text().toInt(&ok);
    if (ok && value > 0) {
        if (countTimer.isEmpty()) {
            countTimer = line1->text();
        }
        remaining = value;
        timer->start();
        emit countdownActiveChanged(true);
    }
    else
    {
        QMessageBox::information(this, "错误", "注意数字有效");
        line1->setText("");
    }
        
}
void QtItemtest::stopButton() {
    if (timer->isActive()) {
        timer->stop();
        emit countdownActiveChanged(false);
    }
}
void QtItemtest::resetButton() {
    timer->stop();
    line1->setText(countTimer);
    remaining = countTimer.toInt();
    emit countdownActiveChanged(false);
}
void QtItemtest::onTimeout() {
    if (remaining > 0) {
        remaining--;
        line1->setText(QString::number(remaining));
    }
    if (remaining <= 0)
    {
        timer->stop();
        emit countdownActiveChanged(false);
        QMessageBox::information(this, "提示", "倒计时结束");
    }
}
void QtItemtest::onCountdownActiveChanged(bool active){
        beginBot->setEnabled(!active);
        stopBot->setEnabled(active);
        resetBot->setEnabled(true);
}