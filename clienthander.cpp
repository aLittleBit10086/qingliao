#include "clienthander.h"

ClientHander::ClientHander(QTcpSocket* soc,serverMainWindow* ser,connectionPool* pol)
    : socket(soc),server(ser),pool(pol)
{
    db=pool->getConnection();
    if(db.isOpen()){
        query=QSqlQuery(db);
    }else
        qDebug()<<"数据库无连接";
}

ClientHander::~ClientHander()
{
    if(db.isOpen())
        pool->releaseConnection(db);
    if(socket!=nullptr)
        delete socket;
}

void ClientHander::do_readyRead()
{
    qDebug()<<"客户端有数据传入";
    //获取客户端数据
    array=socket->readAll();
    jsonDoc=QJsonDocument::fromJson(array);
    jsonObj=jsonDoc.object();
    if(jsonObj.isEmpty()){
        qDebug()<<"jsonObj为空";
        return;
    }
    if(jsonObj["hint"]=="login"){//客户端登录请求
        qDebug()<<"登录请求";
        login(jsonObj);
    }else if(jsonObj["hint"]=="logOut"){
        server->remove_hash(jsonObj["accont"].toString());
    }else if(jsonObj["hint"]=="register"){//客户端注册请求
        qDebug()<<"注册请求";
        regis(jsonObj);
    }else if(jsonObj["hint"]=="getAva"){//客户端获取头像请求
        qDebug()<<"头像请求";
        getAva(jsonObj);
    }else if(jsonObj["hint"]=="insertHash"){//添加线程
        server->insert_hash(jsonObj["accont"].toString(),this);
        qDebug()<<jsonObj["accont"].toString()<<"线程已添加";
    }else if(jsonObj["hint"]=="kickSucessed"){//把客户端挤下线
        server->remove_hash(jsonObj["accont"].toString());
    }else if(jsonObj["hint"]=="searchFriend"){//查找用户
        qDebug()<<"查找用户请求";
        searchAccont(jsonObj);
    }else if(jsonObj["hint"]=="addFriend"){//添加好友申请
        qDebug()<<"添加好友请求";
        addFriend(jsonObj);
    }else if(jsonObj["hint"]=="findRequest"){//寻找好友申请
        qDebug()<<"寻找好友申请";
        findRequest(jsonObj);
    }else if(jsonObj["hint"]=="acceptedRequest"){//同意好友请求
        qDebug()<<"同意好友请求";
        acceptRequest(jsonObj);
    }else if(jsonObj["hint"]=="rejectedRequest"){//拒绝好友请求
        qDebug()<<"拒绝好友请求";
        rejectRequest(jsonObj);
    }else if(jsonObj["hint"]=="findFriends"){//查找好友
        qDebug()<<"查找好友请求";
        findFriends(jsonObj);
    }else if(jsonObj["hint"]=="deleteFriend"){//删除好友
        qDebug()<<"删除好友";
        deleteFriend(jsonObj);
    }else if(jsonObj["hint"]=="changeQuestion"){//修改密保
        qDebug()<<"修改密保";
        changeQuestion(jsonObj);
    }else if(jsonObj["hint"]=="changePassword"){//修改密码
        qDebug()<<"修改密码";
        changePasword(jsonObj);
    }else if(jsonObj["hint"]=="changeSignature"){//修改个性签名
        qDebug()<<"修改个性签名";
        changeSignature(jsonObj);
    }else if(jsonObj["hint"]=="talk"){//发送消息
        qDebug()<<"收到消息";
        talkMessage(jsonObj);
    }else if(jsonObj["hint"]=="findMessage"){//查找消息
        qDebug()<<"查找消息";
        findMessage(jsonObj);
    }
}

void ClientHander::do_disconnected()
{
    this->disconnect();
    this->quit();
}

void ClientHander::login(QJsonObject& obj)
{
    QString accont=obj["accont"].toString();
    QString password=obj["password"].toString();

    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("SELECT COUNT(*) FROM Users WHERE qq_number=:qq AND password=:passwd;");
    query.bindValue(":qq",accont);
    query.bindValue(":passwd",password);
    if(query.exec()){
        query.next();
        if(query.value(0).toInt()==1){//登陆成功
            tempHander=server->contain_hash(accont);
            if(tempHander!=nullptr){
                //处理账号有人登陆的情况
                qDebug()<<"有人登录";
                //把用户挤下线
                tempHander->kick(accont);
            }
            qDebug()<<"登录成功";
            jsonObj=QJsonObject();
            jsonObj["hint"]="loginSucessed";
            jsonObj["accont"]=accont;
            jsonDoc=QJsonDocument(jsonObj);
            array=jsonDoc.toJson();
            socket->write(array);
            socket->flush();
        }else{//登陆失败
            jsonObj=QJsonObject();
            jsonObj["hint"]="loginFailed";
            jsonObj["accont"]=accont;
            jsonObj["password"]=password;
            jsonDoc=QJsonDocument(jsonObj);
            array=jsonDoc.toJson();
            socket->write(array);
            socket->flush();
        }
    }else{
        qDebug()<<"sql语句运行失败";
    }
    query.clear();

}

void ClientHander::regis(QJsonObject& obj)
{
    qDebug()<<"生成账号";
    //为用户生成新账号
    QString accont=QString::number(1);
    for(int i=2;i<=12;i++){
        int num=QRandomGenerator64::global()->bounded(1,10);
        accont+=QString::number(num);
    }
    //账号查重
    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("SELECT COUNT(*) FROM Users WHERE qq_number=:qq");
    query.bindValue(":qq",accont);
    if(query.exec()){
        query.next();
        if(query.value(0).toInt()==1){//此账号已存在
            qDebug()<<"生成账号递归";
            regis(obj);
        }
        else{
            qDebug()<<"账号已生成";
            query.clear();
            query.prepare("INSERT INTO Users VALUES(:qq,:password,:avatar,:nickname,:signature,"
                          ":gender,:question,:answer);");
            query.bindValue(":qq",accont);
            query.bindValue(":password",obj["password"].toString());
            query.bindValue(":avatar",obj["avatar"].toString());
            query.bindValue(":nickname",obj["nickname"].toString());
            query.bindValue(":signature","一起来聊天吧!");
            query.bindValue(":gender",obj["sex"].toString());
            query.bindValue(":question",obj["question"].toString());
            query.bindValue(":answer",obj["answer"].toString());
            //向客户端传数据
            jsonObj=QJsonObject();
            if(query.exec()){
                qDebug("用户注册成功");
                jsonObj["hint"]="registerSucessed";
            }else{
                qDebug("用户注册失败");
                jsonObj["hint"]="registerFailed";
            }
            jsonObj["accont"]=accont;
            jsonDoc=QJsonDocument(jsonObj);
            array=jsonDoc.toJson();
            socket->write(array);
            socket->flush();
            qDebug()<<"已向客户端传达";
        }
    }else{
        qDebug()<<"sql语句运行失败";
    }
    query.clear();
}

void ClientHander::getAva(QJsonObject &obj)
{
    QString accont=obj["accont"].toString();

    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("SELECT avatar FROM Users WHERE qq_number=:qq;");
    query.bindValue(":qq",accont);
    if(!query.exec()){
        qDebug()<<"sql语句执行失败"<<query.lastError().text();
        return;
    }else{
        query.next();
        if(!query.value(0).isValid()){
            qDebug()<<"avatar值为空";
            return;
        }
        jsonObj["hint"]="avaSucessed";
        jsonObj["avatar"]=query.value(0).toString();
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();

        qDebug()<<"发送头像";
    }
    query.clear();
}

void ClientHander::searchAccont(QJsonObject &obj)
{
    QString accont=obj["accont"].toString();
    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("SELECT qq_number,signature,avatar FROM Users WHERE qq_number=:qq;");
    query.bindValue(":qq",accont);
    if(!query.exec()){
        qDebug()<<"searchAccont的sql语句运行失败";
        return;
    }else{
        query.next();
        jsonObj=QJsonObject();
        if(!query.value(0).isNull()){//查找成功
            jsonObj["hint"]="searchSuccessed";
            jsonObj["signature"]=query.value(1).toString();
            jsonObj["avator"]=query.value(2).toString();
            qDebug()<<"查找成功";
        }else{
            jsonObj["hint"]="searchFailed";
            qDebug()<<"查找失败";
        }
        jsonObj["accont"]=accont;
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
    }
}

void ClientHander::addFriend(QJsonObject &obj)
{
    QMutexLocker mLock(&mutex);//数据库锁
    //判断两人是否为好友
    query.prepare("SELECT COUNT(*)"
                  " FROM friends WHERE (user_id=:sender AND friend_id=:receiver)"
                  " OR (user_id=:receiver AND friend_id=:sender);");
    query.bindValue(":sender",obj["senderId"].toString());
    query.bindValue(":receiver",obj["receiveId"].toString());
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }else{
        query.next();
        if(query.value(0).toInt()!=0){
            qDebug()<<"已经是好友";
            return;
        }
    }
    //判断好友申请是否存在
    query.prepare("SELECT COUNT(*) FROM friendrequests"
                  " WHERE ((sender_id=:sender AND receiver_id=:receiver)"
                  " OR (sender_id=:receiver AND receiver_id=:sender))"
                  " AND (status=:status);");
    query.bindValue(":sender",obj["senderId"].toString());
    query.bindValue(":receiver",obj["receiveId"].toString());
    query.bindValue(":status","pending");
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }else{
        query.next();
        if(query.value(0).toInt()!=0){
            qDebug()<<"好友申请已存在";
            return;
        }
    }
    //发送好友请求
    query.prepare("INSERT INTO friendrequests(sender_id,receiver_id,status,time)"
                  " VALUES(:sender,:receiver,:status,CURRENT_TIMESTAMP);");

    query.bindValue(":sender",obj["senderId"].toString());
    query.bindValue(":receiver",obj["receiveId"].toString());
    query.bindValue(":status",obj["status"].toString());
    if(!query.exec()){
        qDebug()<<"addFriend的sql语句运行失败"<<query.lastError().text();
        return;
    }else{
        QString receiver=obj["receiver"].toString();
        hasRequest(receiver);
        qDebug()<<"好友请求已发送";
    }
}

void ClientHander::hasRequest(QString receiver)
{
    tempHander=server->contain_hash(receiver);
    if(tempHander!=nullptr){//用户在线
        tempHander->setStatusBar("有新的好友请求");
    }
}

void ClientHander::setClientButton()
{
    jsonObj["hint"]="changeBtnColor";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"改变按钮颜色";
}

void ClientHander::findRequest(QJsonObject &obj)
{
    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("SELECT friendrequests.sender_id,"
                  "Users.avatar,"
                  "Users.signature,"
                  "Users.nickname,"
                  "friendrequests.time"
                  " FROM friendrequests"
                  " JOIN Users ON friendrequests.sender_id=Users.qq_number"
                  " WHERE receiver_id=:receiver AND status=:statu;");
    query.bindValue(":receiver",obj["receiveId"].toString());
    query.bindValue(":statu",obj["status"].toString());
    if(!query.exec()){//sql语句运行出错
        qDebug()<<query.lastError().text();
        return;
    }else{
        while(query.next()){//多条查询结果循环
            if(!query.value(0).isNull()){//查询结果不为null
                jsonObj=QJsonObject();
                jsonObj["hint"]="requestResult";
                jsonObj["accont"]=query.value(0).toString();
                jsonObj["avator"]=query.value(1).toString();
                jsonObj["signature"]=query.value(2).toString();
                jsonObj["nickname"]=query.value(3).toString();
                jsonObj["time"]=query.value(4).toDateTime().toString("HH:mm");
                jsonDoc=QJsonDocument(jsonObj);
                array=jsonDoc.toJson();
                socket->write(array);
                socket->flush();
                qDebug()<<"发送好友请求查询结果";
                msleep(200);
            }
        }

    }
}
void ClientHander::acceptRequest(QJsonObject& obj)
{
    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare(" UPDATE friendrequests"
                  " set status=:accept"
                  " WHERE sender_id=:sender AND receiver_id=:receiver;");
    query.bindValue(":accept",QString("accepted"));
    query.bindValue(":sender",obj["senderId"].toString());
    query.bindValue(":receiver",obj["receiverId"].toString());
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    //设置好友关系
    query.prepare(" INSERT INTO friends(user_id,friend_id)"
                  " VALUES(:user,:friend);");
    query.bindValue(":user",obj["receiverId"].toString());
    query.bindValue(":friend",obj["senderId"].toString());
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }

    query.prepare(" INSERT INTO friends(user_id,friend_id)"
                  " VALUES(:user,:friend);");
    query.bindValue(":user",obj["senderId"].toString());
    query.bindValue(":friend",obj["receiverId"].toString());
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }

    tempHander=server->contain_hash(obj["senderId"].toString());
    if(tempHander!=nullptr){//用户在线
        tempHander->setStatusBar(QString(obj["receiverId"].toString()+"接受了你的好友请求"));
    }
    qDebug()<<"好友请求已接受";
}

void ClientHander::rejectRequest(QJsonObject& obj)
{
    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare(" UPDATE friendrequests"
                  " SET status=:reject"
                  " WHERE sender_id=:sender AND receiver_id=:receiver;");
    query.bindValue(":reject",QString("rejected"));
    query.bindValue(":sender",obj["senderId"].toString());
    query.bindValue(":receiver",obj["receiverId"].toString());
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }

    tempHander=server->contain_hash(obj["senderId"].toString());
    if(tempHander!=nullptr){//用户在线
        tempHander->setStatusBar(QString(obj["receiverId"].toString()+"拒绝了你的好友请求"));
    }
    qDebug()<<"好友请求已拒绝";
}

void ClientHander::findFriends(QJsonObject &obj)
{
    QMutexLocker mLock(&mutex);//数据库锁
    QString userId=obj["userId"].toString();
    query.prepare("SELECT friends.friend_id,"
                  "Users.avatar,"
                  "Users.signature,"
                  "Users.nickname"
                  " FROM friends"
                  " JOIN Users ON friends.friend_id=Users.qq_number"
                  " WHERE user_id=:user;");
    query.bindValue(":user",userId);
    if(!query.exec()){//运行失败
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }else{
        while(query.next()){
            if(!query.value(0).isNull()){//查询结果不为null
                jsonObj=QJsonObject();
                jsonObj["hint"]="findFriendsSuccessed";
                jsonObj["accont"]=query.value(0).toString();
                jsonObj["avator"]=query.value(1).toString();
                jsonObj["signature"]=query.value(2).toString();
                jsonObj["nickname"]=query.value(3).toString();
                jsonDoc=QJsonDocument(jsonObj);
                array=jsonDoc.toJson();
                socket->write(array);
                socket->flush();
                qDebug()<<"发送查找好友结果";
                msleep(200);
            }
        }
    }


}

void ClientHander::deleteFriend(QJsonObject &obj)
{
    QString userId=obj["userId"].toString();
    QString friendId=obj["friendId"].toString();

    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("DELETE FROM friends"
                  " WHERE user_id=:user AND friend_id=:friend");
    query.bindValue(":user",userId);
    query.bindValue(":friend",friendId);
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    query.prepare("DELETE FROM friends"
                  " WHERE user_id=:user AND friend_id=:friend");
    query.bindValue(":user",friendId);
    query.bindValue(":friend",userId);
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    //刷新两个客户端的数据
    setBtnRefreshClick();

    tempHander=server->contain_hash(friendId);
    if(tempHander!=nullptr){
        tempHander->setBtnRefreshClick();
        msleep(100);
        tempHander->setStatusBar(userId+"已把你删除");
    }
    qDebug()<<"删除好友成功";
}

void ClientHander::setBtnRefreshClick()
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="deleteSuccessed";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
}

void ClientHander::changeQuestion(QJsonObject& obj)
{
    QString accont=obj["accont"].toString();
    QMutexLocker mLock(&mutex);//数据库锁

    query.prepare("UPDATE Users SET question=:ques,answer=:ans"
                  " WHERE qq_number=:qq");
    query.bindValue(":ques",obj["question"].toString());
    query.bindValue(":ans",obj["answer"].toString());
    query.bindValue(":qq",accont);
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    setStatusBar("您的密保已修改");
}

void ClientHander::changePasword(QJsonObject &obj)
{
    QString accont=obj["accont"].toString();
    QMutexLocker mLock(&mutex);//数据库锁

    query.prepare("UPDATE Users SET password=:passwd"
                  " WHERE qq_number=:qq");
    query.bindValue(":passwd",obj["password"].toString());
    query.bindValue(":qq",accont);
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    setStatusBar("您的密码已修改");
}

void ClientHander::changeSignature(QJsonObject &obj)
{
    QString accont=obj["accont"].toString();
    QMutexLocker mLock(&mutex);//数据库锁

    query.prepare("UPDATE Users SET signature=:sig"
                  " WHERE qq_number=:qq");
    query.bindValue(":sig",obj["signature"].toString());
    query.bindValue(":qq",accont);
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    setStatusBar("您的个性签名已修改");
}

void ClientHander::talkMessage(QJsonObject &obj)
{
    QString sender=obj["sender"].toString();
    QString receiver=obj["receiver"].toString();
    QString content=obj["content"].toString();
    QString img=obj["img"].toString();

    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("INSERT INTO messages(sender_id,receiver_id,messagetype,time,content,img)"
                  " VALUES(:sender,:receiver,:type,CURRENT_TIMESTAMP,:content,:img)");
    query.bindValue(":sender",sender);
    query.bindValue(":receiver",receiver);
    query.bindValue(":type","");
    query.bindValue(":content",content);
    query.bindValue(":img","img");

    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }

    obj=QJsonObject();
    obj["hint"]="talkSuccessed";
    obj["text"]=content;
    obj["img"]=img;
    obj["type"]="user";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"消息已存储";

    ClientHander* hander=server->contain_hash(receiver);
    if(hander!=nullptr){
        hander->setStatusBar(sender+"发送了消息");
        msleep(150);
        hander->sendFriendMsg(sender,content,img);
    }
}

void ClientHander::findMessage(QJsonObject &obj)
{
    QMutexLocker mLock(&mutex);//数据库锁
    query.prepare("SELECT sender_id,receiver_id,content,img,time FROM messages"
                  " WHERE ((sender_id=:sender AND receiver_id=:receiver)"
                  " OR (sender_id=:receiver AND receiver_id=:sender))"
                  " ORDER BY time;");
    query.bindValue(":sender",obj["sender"].toString());
    query.bindValue(":receiver",obj["receiver"].toString());
    if(!query.exec()){
        qDebug()<<"sql语句运行失败"<<query.lastError().text();
        return;
    }
    while(query.next()){
        QString sender=query.value(0).toString();
        QString receiver=query.value(1).toString();
        QString content=query.value(2).toString();
        QString img=query.value(3).toString();
        jsonObj["hint"]="findMessageSuccessed";
        jsonObj["sender"]=sender;
        jsonObj["receiver"]=receiver;
        jsonObj["text"]=content;
        jsonObj["img"]=img;
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
        msleep(100);
        qDebug()<<"查找聊天记录成功";
    }
}

void ClientHander::sendFriendMsg(QString send,QString text,QString img)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="friendMessage";
    jsonObj["sender"]=send;
    jsonObj["text"]=text;
    jsonObj["img"]=img;
    jsonObj["type"]="_friend";
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
    qDebug()<<"消息已转发";
}

void ClientHander::setStatusBar(QString str)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="setStatusBar";
    jsonObj["statusData"]=str;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
}

void ClientHander::kick(QString accont)
{
    jsonObj=QJsonObject();
    jsonObj["hint"]="kick";
    jsonObj["accont"]=accont;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
}

QTcpSocket *ClientHander::getSocket()
{
    return socket;
}
void ClientHander::run()
{
    connect(socket,&QTcpSocket::readyRead,this,&ClientHander::do_readyRead);
    connect(socket,&QTcpSocket::disconnected,this,&ClientHander::do_disconnected);
}
