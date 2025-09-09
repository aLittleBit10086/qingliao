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
#include <QDebug>

class ClientHander : public QThread
{
    Q_OBJECT
public:
    explicit ClientHander(QTcpSocket* socket,serverMainWindow* server,connectionPool* pol);
    ~ClientHander();

    void do_readyRead();

    void do_disconnected();

    void login(QJsonObject& obj);//客户端登录请求

    void regis(QJsonObject& obj);//客户端注册请求

    void getAva(QJsonObject& obj);//客户端获取头像请求

    void searchAccont(QJsonObject& obj);//查找账号

    void addFriend(QJsonObject& obj);//添加好友申请

    void hasRequest(QString receiver);//添加好友提示

    void setClientButton();//设置客户端好友提示按钮

    void findRequest(QJsonObject& obj);//寻找好友请求

    void acceptRequest(QJsonObject& obj);//同意好友请求

    void rejectRequest(QJsonObject& obj);//拒绝好友请求

    void findFriends(QJsonObject& obj);//查找好友请求

    void deleteFriend(QJsonObject& obj);//删除好友

    void setBtnRefreshClick();//让客户端刷新数据

    void changeQuestion(QJsonObject& obj);//修改密保

    void changePasword(QJsonObject& obj);//修改密码

    void changeSignature(QJsonObject& obj);//修改个性签名

    void talkMessage(QJsonObject& obj);//存储聊天信息

    void findMessage(QJsonObject& obj);//查找聊天信息

    void sendFriendMsg(QString send,QString text,QString img);//转发朋友的消息

    void setStatusBar(QString str);//让客户端更新标签栏数据

    void kick(QString accont);//把用户挤下线

    QTcpSocket* getSocket();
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

    ClientHander* tempHander=nullptr;//临时客户端
signals:

    // QThread interface
protected:
    void run() override;
};


#endif // CLIENTHANDER_H
