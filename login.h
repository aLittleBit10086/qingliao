#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QLinearGradient>
#include <QTimer>
#include <QPainter>
#include <QBrush>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QBuffer>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include "registersucess.h"
#include <QDebug>

namespace Ui {
class LogIn;
}

class LogIn : public QWidget
{
    Q_OBJECT

public:
    explicit LogIn(QWidget *parent = nullptr);
    ~LogIn();

    void setAppPicture();//设置app头像

    void setAppGradient();//设置背景渐变

    void setRegularExpression();

    bool tcpConnect();//连接服务端

private:
    Ui::LogIn *ui;

    QTimer gradient_timer;
    int gradient_offset=0;

    QJsonObject jsonObj;
    QJsonDocument jsonDoc;
    QByteArray array;
    QTcpSocket* socket=nullptr;
    QRegularExpressionValidator* validator=nullptr;

    RegisterSucess* registerSucess=nullptr;//注册成功提示

private slots:
    void gradient_timer_TimeOut();

    // QWidget interface
    void on_pushButton_login_clicked();//登录

    void do_readyRead();//接收服务端数据

    void on_pushButton_register_clicked();//注册

protected:
    void paintEvent(QPaintEvent *event) override;


};


#endif // LOGIN_H
