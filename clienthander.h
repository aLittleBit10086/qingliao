#ifndef CLIENTHANDER_H
#define CLIENTHANDER_H

#include <QObject>
#include <QTcpSocket>
#include <QThread>
#include <QJsonObject>
#include <QJsonDocument>
#include <QByteArray>
#include <QSqlDatabase>
#include <QSqlQuery>
#include "serverMainWindow.h"
#include "connectionpool.h"
#include <QReadWriteLock>
#include <QWriteLocker>
#include <QReadLocker>
#include <QMutexLocker>
#include <QMutex>
#include <QRandomGenerator64>

class ClientHander : public QThread
{
    Q_OBJECT
public:
    explicit ClientHander(QTcpSocket* socket,serverMainWindow* server,connectionPool* pol);
    ~ClientHander();

    void do_readyRead();

    void login(QJsonObject& obj);//客户端登录请求

    void regis(QJsonObject& obj);//客户端注册请求
private:
    QTcpSocket* socket=nullptr;
    serverMainWindow* server=nullptr;
    QJsonObject jsonObj;
    QJsonDocument jsonDoc;
    QByteArray array;
    QSqlDatabase db;
    QSqlQuery query;
    connectionPool* pool;
    QMutex mutex;//数据库锁

signals:

    // QThread interface
protected:
    void run() override;
};


#endif // CLIENTHANDER_H
