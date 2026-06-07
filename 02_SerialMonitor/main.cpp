#include "view/serialmonitor.h"
#include "controller/serialmonitorcontroller.h"
#include "service/serialmonitorservice.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    SerialMonitor w;
    qRegisterMetaType<PortSet>("PortSet");
    SerialMonitorService service;
    serialmonitorController controller(&w, &service);
    w.show();
    return QApplication::exec();
}
