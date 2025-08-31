#include "serverMainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    serverMainWindow w;
    w.show();
    return a.exec();
}
