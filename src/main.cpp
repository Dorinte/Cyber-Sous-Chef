#include "ui/mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow window;
    //w.show();
    window.showMaximized();
    return QApplication::exec();
}
