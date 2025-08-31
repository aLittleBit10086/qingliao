#ifndef SERVERMAINWINDOW_H
#define SERVERMAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QTcpServer>
#include <QTcpSocket>
#include <QSqlQuery>
#include <QHash>
#include "connectionpool.h"

class ClientHander;

QT_BEGIN_NAMESPACE
namespace Ui {
class serverMainWindow;
}
QT_END_NAMESPACE

class serverMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    serverMainWindow(QWidget *parent = nullptr);
    ~serverMainWindow();

    void connectDatabase();

    void showDatabase(QString table="Users");

    void insert_hash(QString qq_num,ClientHander* hand);//存入线程池

    ClientHander* contain_hash(QString accont);//线程池检查
private slots:
    void on_pushButton_startServer_clicked();//开启服务器

    void do_newConnection();//有新的客户端连接


private:
    Ui::serverMainWindow *ui;

    QSqlDatabase db;
    QSqlQuery query;
    QTcpServer tcpServer;
    QTcpSocket* tcpSocket;
    QSqlTableModel tableModel;
    connectionPool* pool;
    QHash<QString,ClientHander*> clientHander;//线程池
};
#endif // SERVERMAINWINDOW_H
