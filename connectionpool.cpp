#include "connectionpool.h"

connectionPool* connectionPool::instanse = nullptr;
int connectionPool::dbNum=1;

connectionPool::connectionPool()//构造
{
    QSqlDatabase db=QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("192.168.2.215");
    db.setPort(3306);
    db.setUserName("root");
    db.setPassword("123456");
    db.setDatabaseName("kuailiao_db");
    if(!db.open()){
        QSqlError error=db.lastError();
        qDebug()<<"数据库打开失败"<<error.text();
    }else{
        QSqlQuery query(db);
        if(!query.exec("USE `kuailiao_db`;"))
            return;
        //创建Users表
        query.exec("CREATE TABLE IF NOT EXISTS Users("
                   "`qq_number` VARCHAR(20) PRIMARY KEY,"
                   "`password` VARCHAR(255) NOT NULL,"
                   "`avatar` BLOB,"
                   "`nickname` VARCHAR(50),"
                   "`signature` TEXT,"
                   "`gender` varchar(10) CHECK(gender IN('男','女','其他')),"
                   "`question` varchar(255),"
                   "`answer` varchar(255));"
                );
        if(query.lastError().isValid())
            qDebug()<<"Users表出错:"<<query.lastError().text();
        //创建Friends表
        query.exec("CREATE TABLE IF NOT EXISTS Friends("
                   "`friendship_id` integer AUTO_INCREMENT PRIMARY KEY,"
                   "`user_id` VARCHAR(20),"
                   "`friend_id` VARCHAR(20),"
                   "FOREIGN KEY(user_id) REFERENCES Users(qq_number) ON DELETE CASCADE,"
                   "FOREIGN KEY(friend_id) REFERENCES Users(qq_number) ON DELETE CASCADE);"
                   );
        if(query.lastError().isValid())
            qDebug()<<"Friends表出错:"<<query.lastError().text();
        //创建FriendRequests表
        query.exec("CREATE TABLE IF NOT EXISTS FriendRequests("
                   "`request_id` integer AUTO_INCREMENT PRIMARY KEY,"
                   "`sender_id` VARCHAR(20),"
                   "`receiver_id` VARCHAR(20),"
                   "`status` VARCHAR(20) CHECK(status IN('pending','accepted','rejected')),"
                   "`time` timestamp,"
                   "FOREIGN KEY(sender_id) REFERENCES Users(qq_number) ON DELETE CASCADE,"
                   "FOREIGN KEY(receiver_id) REFERENCES Users(qq_number) ON DELETE CASCADE);"
                   );
        if(query.lastError().isValid())
            qDebug()<<"FriendRequests表出错:"<<query.lastError().text();
        //创建Messages表
        query.exec("CREATE TABLE IF NOT EXISTS Messages("
                   "`message_id` integer AUTO_INCREMENT PRIMARY KEY,"
                   "`sender_id` VARCHAR(20),"
                   "`receiver_id` VARCHAR(20),"
                   "`context` longtext,"
                   "`status` varchar(20),"
                   "`messagetype` varchar(20),"
                   "`filename` varchar(20),"
                   "`time` timestamp,"
                   "FOREIGN KEY(sender_id) REFERENCES Users(qq_number) ON DELETE CASCADE,"
                   "FOREIGN KEY(receiver_id) REFERENCES Users(qq_number) ON DELETE CASCADE);"
                   );
        if(query.lastError().isValid())
            qDebug()<<"Messages表出错:"<<query.lastError().text();
    }
    db.close();
}

connectionPool::~connectionPool()//析构
{
    while(!pool.isEmpty()){
        QSqlDatabase database=pool.dequeue();
        database.close();
    }
    if(instanse!=nullptr)
        delete instanse;
}

connectionPool* connectionPool::getInstanse()//单例模式
{
    if(instanse==nullptr)
        instanse=new connectionPool;
    return instanse;
}

QSqlDatabase connectionPool::getConnection()
{
    QMutexLocker locker(&mutex);
    if(!pool.isEmpty()){//池内不为空
        QSqlDatabase database=pool.dequeue();
        if(database.isOpen()){
            qDebug()<<"现有的连接";
            return database;
        }else{
            database.close();
            qDebug()<<"连接已关闭，丢弃该连接，尝试创建新连接...";
            return getConnection();
        }
    }else if(pool.size()<maxConnect){
        QSqlDatabase db=QSqlDatabase::addDatabase("QMYSQL",QString::number(dbNum++));
        db.setHostName("192.168.2.215");
        db.setPort(3306);
        db.setUserName("root");
        db.setPassword("123456");
        db.setDatabaseName("kuailiao_db");
        if(db.open()){
            qDebug()<<"新建的连接";
            return db;
        }else{
            QSqlError error=db.lastError();
            qDebug()<<"数据库打开失败"<<error.text();
            return QSqlDatabase();
        }
    }else{
        qDebug()<<"连接池已满";
        return QSqlDatabase();
    }
}

void connectionPool::releaseConnection(QSqlDatabase &database)
{
    QMutexLocker locker(&mutex);
    if(pool.size()<maxConnect){
        pool.enqueue(database);
    }
    else{
        database.close();
    }
}
