#ifndef CONNECTIONPOOL_H
#define CONNECTIONPOOL_H

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMutex>
#include <QMutexLocker>
#include <QQueue>

class connectionPool : public QObject
{
public:
    static connectionPool* getInstanse();
    QSqlDatabase getConnection();//从池内获取数据库连接
    void releaseConnection(QSqlDatabase& database);//释放数据库连接
private:
    static connectionPool* instanse;
    explicit connectionPool();
    ~connectionPool();
    QQueue<QSqlDatabase> pool;//连接池
    quint32 maxConnect=300;//最大连接数
    QMutex mutex;//互斥锁
    static int dbNum;//数据库名
};



#endif // CONNECTIONPOOL_H
