#ifndef KUAILIAOWINDOW_H
#define KUAILIAOWINDOW_H

#include <QObject>
#include <QMainWindow>
#include <QPainter>
#include <QBrush>
#include <QLinearGradient>
#include <QTcpSocket>
#include <QStringListModel>
#include <QJsonObject>
#include <QJsonDocument>
#include <QByteArray>
#include <QMessageBox>

namespace Ui {
class kuaiLiaoWindow;
}

class kuaiLiaoWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit kuaiLiaoWindow(QString act,QTcpSocket* soc);
    ~kuaiLiaoWindow();

    bool tcpConnect();

    void setAva();//设置用户头像

    void do_readyRead();

    void insertHash();//让服务端把这个线程添加到哈希表里

private:
    Ui::kuaiLiaoWindow *ui;

    QTcpSocket* socket=nullptr;
    QString accont="";
    QJsonObject jsonObj;
    QJsonDocument jsonDoc;
    QByteArray array;
    // QWidget interface
protected:
    void paintEvent(QPaintEvent *event) override;
private slots:
    void on_pushButton_contact_clicked();
    void on_pushButton_message_clicked();
    void on_pushButton_4_clicked();
};


#endif // KUAILIAOWINDOW_H
