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
#include "friendrequest.h"
#include "friendrequestdialog.h"
#include <QPalette>
#include <QBuffer>
#include <QModelIndex>
#include <QFileDialog>
#include <QFile>

class talkModel;
class talkDelegate;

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

    void searchSuccessed(QJsonObject& obj);//查找用户成功，设置添加好友界面的一些属性

    void initFriends();//查找好友

    void friendMessage();//收到朋友消息

private:
    Ui::kuaiLiaoWindow *ui;

    QTcpSocket* socket=nullptr;
    QString accont="";
    QJsonObject jsonObj;
    QJsonDocument jsonDoc;
    QByteArray array;

    FriendRequest* request=nullptr;//添加好友界面
    friendRequestDialog* requestDialog=nullptr;//好友申请界面

    friendRequestListModel* listFriendModel=nullptr;//朋友页面列表模型
    friendRequestListDelegate* listFriendDelegate=nullptr;//朋友页面列表代理

    talkModel* talkmodel=nullptr;//聊天模型
    talkDelegate* talkdelegate=nullptr;//聊天代理

    QLabel* statuInfo=nullptr;//状态栏消息

    void setStatusBar(QString str);//设置状态栏文字

    QString currentFriend;
protected:
    void paintEvent(QPaintEvent *event) override;
private slots:
    void on_pushButton_contact_clicked();//切换到好友界面
    void on_pushButton_message_clicked();//切换到聊天界面
    void on_pushButton_4_clicked();//切换到设置界面

    void on_btn_addFriend_clicked();//添加好友按钮，创建添加好友界面
    void do_searchFriend(QString accont);//搜索好友
    void do_addFriend(QString accont);//添加好友请求

    void on_pushButton_friendRequest_clicked();//有新的好友请求，创建好友请求界面

    void do_requestAccepted(QString friendId);//同意好友请求

    void do_requestRejected(QString friendId);//拒绝好友请求

    void on_pushButton_refresh_clicked();//刷新好友数据

    void on_listFriends_clicked(const QModelIndex &index);//好友界面点击

    void on_contact_deleteFriend_clicked();//删除好友

    void on_btn_changeQuestion_clicked();//修改密保

    void on_btn_changePassword_clicked();//修改密码

    void on_btn_changeSignature_clicked();//修改个性签名

    void talkSuccessed();//消息存储成功

    void findMessageSuccessd();//查找聊天记录成功

    void on_listFriendMessage_clicked(const QModelIndex &index);//聊天界面点击

    void on_btn_talk_clicked();//发送聊天信息

    void on_pushButton_clicked();//查看历史消息

};


#endif // KUAILIAOWINDOW_H
