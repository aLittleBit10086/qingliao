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

    bool tcpConnect();//连接服务端
private:
    Ui::LogIn *ui;

    QTimer gradient_timer;
    int gradient_offset=0;

    QJsonObject jsonObj;
    QJsonDocument jsonDoc;
    QByteArray array;
    QTcpSocket socket;
private slots:
    void gradient_timer_TimeOut();

    // QWidget interface
    void on_pushButton_login_clicked();//登录

    void do_readyRead();//接收服务端数据
    void do_connected();//连接服务端成功

protected:
    void paintEvent(QPaintEvent *event) override;
};


#endif // LOGIN_H
