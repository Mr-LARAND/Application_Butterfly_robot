#include "core/TelemetryData.h"
#include "gui/MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    qRegisterMetaType<TelemetryData>("TelemetryData");

    MainWindow window;
    window.show();

    return app.exec();
}