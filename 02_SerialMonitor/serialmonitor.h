#ifndef SERIALMONITOR_H
#define SERIALMONITOR_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class SerialMonitor;
}
QT_END_NAMESPACE

class SerialMonitor : public QWidget
{
    Q_OBJECT

public:
    explicit SerialMonitor(QWidget *parent = nullptr);
    ~SerialMonitor() override;

private:
    Ui::SerialMonitor *ui;
};
#endif // SERIALMONITOR_H
