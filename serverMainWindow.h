#ifndef SERVERMAINWINDOW_H
#define SERVERMAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QTcpServer>
#include <QTcpSocket>
#include <QSqlQuery>
#include <QHash>
#include <QReadWriteLock>
#include <QReadLocker>
#include <QWriteLocker>
#include "connectionpool.h"
#include <QDebug>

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

    ClientHander* contain_hash(QString accont);//从线程池中检查

    void remove_hash(QString accont);//从线程池中删除
private slots:
    void on_pushButton_startServer_clicked();//开启服务器

    void do_newConnection();//有新的客户端连接

    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_refresh_clicked();

private:
    Ui::serverMainWindow *ui;
    QSqlDatabase db;
    QTcpServer tcpServer;
    QTcpSocket* tcpSocket;
    QSqlTableModel tableModel;
    connectionPool* pool;
    QHash<QString,ClientHander*> clientHander;//线程池

    QReadWriteLock lock;//读写锁
};
#endif // SERVERMAINWINDOW_H
