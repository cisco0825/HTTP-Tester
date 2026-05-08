#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("HTTPTester");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("HTTPTester");

    MainWindow window;
    window.show();

    return app.exec();
}