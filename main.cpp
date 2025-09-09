#include <QApplication>
#include "login.h"
#include <QTcpSocket>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    LogIn w;//登录界面
    w.show();

    LogIn w2;//登录界面
    w2.show();

    LogIn w3;//登录界面
    w3.show();

    return a.exec();
}
