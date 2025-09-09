#include "kuailiaowindow.h"
#include "ui_kuailiaowindow.h"

#include "friendrequestmessage.h"
#include "friendrequestlistmodel.h"
#include "friendrequestlistdelegate.h"

#include "changquestion.h"
#include "changepassword.h"
#include "changesignature.h"

#include "talkdelegate.h"
#include "talkmodel.h"
#include "talkmessage.h"


kuaiLiaoWindow::kuaiLiaoWindow(QString act,QTcpSocket* soc)
    : ui(new Ui::kuaiLiaoWindow)
    , socket(soc)
    , accont(act)
{
    ui->setupUi(this);

    while(!socket->disconnect());
    connect(socket,&QTcpSocket::readyRead,this,&kuaiLiaoWindow::do_readyRead);

    //设置用户头像
    setAva();

    //设置朋友页面列表模型及代理
    listFriendModel=new friendRequestListModel(this);
    listFriendDelegate=new friendRequestListDelegate(this);
    ui->listFriends->setModel(listFriendModel);
    ui->listFriends->setItemDelegate(listFriendDelegate);
    ui->listFriendMessage->setModel(listFriendModel);
    ui->listFriendMessage->setItemDelegate(listFriendDelegate);

    //设置聊天模型及代理
    talkmodel=new talkModel(this);
    talkdelegate=new talkDelegate(this);
    ui->talkView->setModel(talkmodel);
    ui->talkView->setItemDelegate(talkdelegate);

    //设置状态栏
    statuInfo=new QLabel(this);
    statuInfo->setMinimumWidth(this->width());
    statuInfo->setStyleSheet("color:black");
    QFont font=statuInfo->font();
    font.setPointSize(14);
    statuInfo->setFont(font);
    ui->statusbar->addWidget(statuInfo);

    insertHash();
}
kuaiLiaoWindow::~kuaiLiaoWindow()
{
    if(socket!=nullptr){
        socket->disconnectFromHost();
        delete socket;
    }
    if(request!=nullptr)
        delete request;

    if(requestDialog!=nullptr)
        delete requestDialog;

    delete ui;
}

bool kuaiLiaoWindow::tcpConnect()
{
    if(socket->state()!= QAbstractSocket::ConnectedState)
    {
        socket->connectToHost("192.168.2.215",60000);
        if(socket->waitForConnected(2000)){
            connect(socket,&QTcpSocket::readyRead,this,&kuaiLiaoWindow::do_readyRead);
            return true;
        }
        else
            return false;
    }else if(socket->state() == QAbstractSocket::ConnectedState)
        return true;
}

void kuaiLiaoWindow::setAva()
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="getAva";
    jsonObj["accont"]=accont;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();

    qDebug()<<"kuaiLiaoWindow::发送获取头像请求";
}

void kuaiLiaoWindow::do_readyRead()
{
    array=socket->readAll();
    jsonDoc=QJsonDocument::fromJson(array);
    jsonObj=jsonDoc.object();
    if(jsonObj["hint"]=="avaSucessed"){//获取头像成功
        //设置头像
        qDebug()<<"array:"<<"获取头像成功";
        QByteArray avaArray=jsonObj["avatar"].toString().toUtf8();
        QPixmap pic;
        pic.loadFromData(QByteArray::fromBase64(avaArray));
        ui->avatar->setPixmap(pic.scaled(ui->avatar->width(),ui->avatar->height()));
    }else if(jsonObj["hint"]=="kick"){//被挤下线
        jsonObj["hint"]="kickSucessed";
        jsonObj["accont"]=accont;
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
        QMessageBox::critical(this,"error",jsonObj["accont"].toString()+"已有人登录");
        this->close();
        qDebug()<<accont<<"被挤下线";
    }else if(jsonObj["hint"]=="searchSuccessed"){//查找用户成功
        searchSuccessed(jsonObj);
    }else if(jsonObj["hint"]=="searchFailed"){//查找用户失败
        if(request==nullptr){
            qDebug()<<"无添加好友界面";
        }else{
            request->displayError("查无此人");
            request->setAddEnabled(false);
        }
    }else if(jsonObj["hint"]=="changeBtnColor"){//改变按钮颜色
        ui->pushButton_friendRequest->setIcon(QIcon(":/pics/pictures/newFriend_alarm.png"));
    }else if(jsonObj["hint"]=="requestResult"){//好友请求查询结果
        //头像
        QByteArray arr=jsonObj["avator"].toString().toUtf8();
        arr=QByteArray::fromBase64(arr);
        //时间
        QDateTime date=QDateTime::fromString(jsonObj["time"].toString(),"HH:mm");
        friendRequestMessage msg(arr,jsonObj["accont"].toString(),date,
                                 jsonObj["signature"].toString(),jsonObj["nickname"].toString());
        requestDialog->pushBackMessage(msg);
        qDebug()<<"添加好友申请数据";
    }else if(jsonObj["hint"]=="findFriendsSuccessed"){//查找好友结果
        QByteArray arr=jsonObj["avator"].toString().toUtf8();
        arr=QByteArray::fromBase64(arr);
        friendRequestMessage msg(arr,jsonObj["accont"].toString(),QDateTime::fromString(""),
                                 jsonObj["signature"].toString(),jsonObj["nickname"].toString());
        listFriendModel->addMessage(msg);
        qDebug()<<"添加好友数据";
    }else if(jsonObj["hint"]=="deleteSuccessed"){//更新界面数据
        ui->pushButton_refresh->click();
    }else if(jsonObj["hint"]=="setStatusBar"){//更新状态栏消息
        statuInfo->setText(jsonObj["statusData"].toString());
    }else if(jsonObj["hint"]=="talkSuccessed"){//消息存储成功
        talkSuccessed();
    }else if(jsonObj["hint"]=="findMessageSuccessed"){//查找聊天记录成功
        findMessageSuccessd();
    }else if(jsonObj["hint"]=="friendMessage"){//收到朋友的消息
        qDebug()<<"朋友消息";
        friendMessage();
    }
}

void kuaiLiaoWindow::insertHash()
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="insertHash";
    jsonObj["accont"]=accont;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<accont<<"请求添加线程";
}

void kuaiLiaoWindow::searchSuccessed(QJsonObject &obj)
{
    if(request==nullptr){
        qDebug()<<"无添加好友界面";
        return;
    }
    QByteArray arrayAva=jsonObj["avator"].toString().toUtf8();
    QPixmap pic;
    pic.loadFromData(QByteArray::fromBase64(arrayAva));
    request->setAva(pic);

    request->setAccont(obj["accont"].toString());
    request->setSignature(obj["signature"].toString());
    request->setAddEnabled(true);
}

void kuaiLiaoWindow::initFriends()
{
    //查找好友
    jsonObj=QJsonObject();
    jsonObj["hint"]="findFriends";
    jsonObj["userId"]=accont;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"查找好友";
}

void kuaiLiaoWindow::friendMessage()
{
    //当前点击的用户需与发送的用户一直才可以更新数据
    QString sender=jsonObj["sender"].toString();
    if(sender!=currentFriend){
        qDebug()<<sender;
        qDebug()<<currentFriend;
        return;
    }
    QString text=jsonObj["text"].toString();
    QByteArray img=jsonObj["img"].toString().toUtf8();
    img=QByteArray::fromBase64(img);
    QByteArray ava=ui->listFriendMessage->currentIndex().data(friendRequestListModel::avatorRole).toByteArray();
    QString typestr=jsonObj["type"].toString();
    talkMessage::msgRoles t;
    if(typestr=="user")
        t=talkMessage::user;
    else if(typestr=="_friend")
        t=talkMessage::_friend;
    else{
        qDebug()<<"无类型";
        return;
    }
    talkMessage msg(text,img,ava,t);
    talkmodel->addMessage(msg);
    qDebug()<<"朋友消息已更新";

}



void kuaiLiaoWindow::setStatusBar(QString str)
{
    statuInfo->setText(str);
}

void kuaiLiaoWindow::paintEvent(QPaintEvent *event)
{
    QPainter paint(this);
    QLinearGradient gradient(0,0,this->width(),this->height());
    gradient.setColorAt(0.0, QColor(226, 211, 218));
    gradient.setColorAt(1.0, QColor(216, 217, 232));
    QBrush brush(gradient);
    paint.setBrush(brush);
    paint.drawRect(this->rect());
    QMainWindow::paintEvent(event);
}

void kuaiLiaoWindow::on_pushButton_contact_clicked()//切换到好友
{
    ui->stackedWidget->setCurrentIndex(1);
}


void kuaiLiaoWindow::on_pushButton_message_clicked()//切换到聊天
{
    ui->stackedWidget->setCurrentIndex(0);
}


void kuaiLiaoWindow::on_pushButton_4_clicked()//切换到设置
{
    ui->stackedWidget->setCurrentIndex(2);
}


void kuaiLiaoWindow::on_btn_addFriend_clicked()
{
    if(request!=nullptr){
        request->close();
        delete request;
    }
    request=new FriendRequest(accont);
    request->setAva(ui->avatar->pixmap());
    connect(request,&FriendRequest::searchFriend,this,&kuaiLiaoWindow::do_searchFriend);
    connect(request,&FriendRequest::addFriend,this,&kuaiLiaoWindow::do_addFriend);

    request->show();
}

void kuaiLiaoWindow::do_searchFriend(QString accont)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="searchFriend";
    jsonObj["accont"]=accont;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
}

void kuaiLiaoWindow::do_addFriend(QString receive)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="addFriend";
    jsonObj["senderId"]=accont;
    jsonObj["receiveId"]=receive;
    jsonObj["status"]="pending";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();

}


void kuaiLiaoWindow::on_pushButton_friendRequest_clicked()//好友申请界面
{
    ui->pushButton_friendRequest->setIcon(QIcon(":/pics/pictures/newFriend.png"));
    if(requestDialog!=nullptr){
        requestDialog->close();
        delete requestDialog;
    }
    requestDialog=new friendRequestDialog();
    connect(requestDialog,&friendRequestDialog::accepted,this,&kuaiLiaoWindow::do_requestAccepted);
    connect(requestDialog,&friendRequestDialog::rejected,this,&kuaiLiaoWindow::do_requestRejected);
    requestDialog->show();

    jsonObj=QJsonObject();
    jsonObj["hint"]="findRequest";
    jsonObj["receiveId"]=accont;
    jsonObj["status"]="pending";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"寻找好友请求";
}

void kuaiLiaoWindow::do_requestAccepted(QString friendId)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="acceptedRequest";
    jsonObj["senderId"]=friendId;
    jsonObj["receiverId"]=accont;
    jsonObj["status"]="accepted";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"同意好友请求";
}

void kuaiLiaoWindow::do_requestRejected(QString friendId)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="rejectedRequest";
    jsonObj["senderId"]=friendId;
    jsonObj["receiverId"]=accont;
    jsonObj["status"]="rejected";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"拒绝好友请求";
}

void kuaiLiaoWindow::on_pushButton_refresh_clicked()
{
    listFriendModel->removeAllMessage();
    initFriends();
}


void kuaiLiaoWindow::on_listFriends_clicked(const QModelIndex &index)
{
    ui->contact_deleteFriend->setEnabled(true);

    QByteArray ava=index.data(friendRequestListModel::avatorRole).toByteArray();
    QPixmap avator;
    avator.loadFromData(ava);

    ui->contact_avator->setPixmap(avator.scaled(avator.width(),avator.height()));
    ui->contact_name->setText(index.data(friendRequestListModel::accontRole).toString());
    ui->contact_signature->setText(index.data(friendRequestListModel::signatureRole).toString());

    //设置背景图片
    QPixmap avator_frame=avator;
    QPalette plet;
    plet.setBrush(QPalette::Window,QBrush(avator_frame.scaled(ui->frame_avator->width(),
                                                               ui->frame_avator->height()) ));
    ui->frame_avator->setPalette(plet);
    ui->frame_avator->setAutoFillBackground(true);
}


void kuaiLiaoWindow::on_contact_deleteFriend_clicked()
{
    QString userId=accont;
    QString friendId=ui->contact_name->text();
    jsonObj=QJsonObject();
    jsonObj["hint"]="deleteFriend";
    jsonObj["userId"]=userId;
    jsonObj["friendId"]=friendId;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"删除好友";

    ui->contact_deleteFriend->setEnabled(false);
    ui->btn_talk->setEnabled(true);
}


void kuaiLiaoWindow::on_btn_changeQuestion_clicked()
{
    //创建修改密保界面
    changQuestion changeUi;
    changeUi.setWindowFlag(Qt::FramelessWindowHint);
    connect(&changeUi,&changQuestion::sendChangeQuesion,this,[&](){
        jsonObj=QJsonObject();
        jsonObj["hint"]="changeQuestion";
        jsonObj["accont"]=accont;
        jsonObj["question"]=changeUi.getQuestion();
        jsonObj["answer"]=changeUi.getAnswer();
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
        qDebug()<<"发送密保问题";
    });
    changeUi.exec();
}


void kuaiLiaoWindow::on_btn_changePassword_clicked()//修改密码
{
    changePassword changeUi;
    changeUi.setWindowFlag(Qt::FramelessWindowHint);
    connect(&changeUi,&changePassword::sendChangePassword,this,[&](){
        jsonObj=QJsonObject();
        jsonObj["hint"]="changePassword";
        jsonObj["accont"]=accont;
        jsonObj["password"]=changeUi.getPassword();
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
        qDebug()<<"发送密码";
    });
    changeUi.exec();
}


void kuaiLiaoWindow::on_btn_changeSignature_clicked()
{
    changeSignature changeUi;
    changeUi.setWindowFlag(Qt::FramelessWindowHint);
    connect(&changeUi,&changeSignature::sendSignature,this,[&](){
        jsonObj=QJsonObject();
        jsonObj["hint"]="changeSignature";
        jsonObj["accont"]=accont;
        jsonObj["signature"]=changeUi.getSignature();
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
        qDebug()<<"发送个性签名";
    });
    changeUi.exec();
}

void kuaiLiaoWindow::talkSuccessed()
{
    QString text=jsonObj["text"].toString();
    QByteArray img=jsonObj["img"].toString().toUtf8();
    img=QByteArray::fromBase64(img);

    QByteArray ava="";
    QBuffer buffer(&ava);
    if(!buffer.open(QIODevice::WriteOnly)){
        qDebug()<<"缓冲区打开失败"<<buffer.errorString();
        return;
    }
    QPixmap pic=ui->avatar->pixmap();
    pic.save(&buffer,"PNG",0);

    QString typestr=jsonObj["type"].toString();
    talkMessage::msgRoles t;
    if(typestr=="user")
        t=talkMessage::user;
    else if(typestr=="_friend")
        t=talkMessage::_friend;
    else
        return;
    talkMessage msg(text,img,ava,t);
    talkmodel->addMessage(msg);
}

void kuaiLiaoWindow::findMessageSuccessd()
{
    QString sender=jsonObj["sender"].toString();
    QString text=jsonObj["text"].toString();
    QByteArray img=jsonObj["img"].toString().toUtf8();
    img=QByteArray::fromBase64(img);

    QByteArray ava="";
    talkMessage::msgRoles t;
    if(sender==accont){
        t=talkMessage::user;
        QBuffer buffer(&ava);
        if(!buffer.open(QIODevice::WriteOnly)){
            qDebug()<<"缓冲区打开失败"<<buffer.errorString();
            return;
        }
        QPixmap pic=ui->avatar->pixmap();
        pic.save(&buffer,"PNG",0);
    }else{
        t=talkMessage::_friend;
        QModelIndex index=ui->listFriendMessage->currentIndex();
        ava=listFriendModel->data(index,friendRequestListModel::avatorRole).toByteArray();
    }
    talkMessage msg(text,img,ava,t);
    talkmodel->addMessage(msg);
}


void kuaiLiaoWindow::on_listFriendMessage_clicked(const QModelIndex &index)
{
    ui->frame_2->setEnabled(true);
    talkmodel->removeAllMessage();


    QByteArray arr=index.data(friendRequestListModel::avatorRole).toByteArray();
    QPixmap avator_talk;
    avator_talk.loadFromData(arr);
    QPalette plet;
    plet.setBrush(QPalette::Window,QBrush(avator_talk.scaled(ui->talkView->width(),
                                                              ui->talkView->height()) ));
    ui->talkView->setPalette(plet);
    ui->talkView->setAutoFillBackground(true);

    currentFriend=index.data(friendRequestListModel::accontRole).toString();
}


void kuaiLiaoWindow::on_btn_talk_clicked()
{
    if(ui->lineEdit_msg->text().isEmpty()){
        qDebug()<<"消息为空";
        return;
    }
    jsonObj=QJsonObject();
    jsonObj["hint"]="talk";
    jsonObj["sender"]=accont;
    jsonObj["receiver"]=ui->listFriendMessage->currentIndex().data(friendRequestListModel::accontRole).toString();
    jsonObj["content"]=ui->lineEdit_msg->text();
    jsonObj["img"]="";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    ui->lineEdit_msg->clear();
    qDebug()<<"发送消息";
}

void kuaiLiaoWindow::on_pushButton_clicked()
{
    talkmodel->removeAllMessage();
    jsonObj=QJsonObject();
    jsonObj["hint"]="findMessage";
    QModelIndex index=ui->listFriendMessage->currentIndex();
    jsonObj["sender"]=accont;
    jsonObj["receiver"]=listFriendModel->data(index,friendRequestListModel::accontRole).toString();
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"查看历史消息";
}

