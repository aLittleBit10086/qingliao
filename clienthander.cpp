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
    db=pool->getConnection();
    if(db.isOpen())
        pool->releaseConnection(db);
    this->disconnect();
}

void ClientHander::do_readyRead()
{
    qDebug()<<"客户端有数据传入";
    //获取客户端数据
    array=socket->readAll();
    jsonDoc=QJsonDocument::fromJson(array);
    jsonObj=jsonDoc.object();
    if(jsonObj.isEmpty())
        return;

    if(jsonObj["hint"]=="login"){//客户端登录请求
        qDebug()<<"登录请求";
        login(jsonObj);
    }else if(jsonObj["hint"]=="register"){//客户端注册请求
        qDebug()<<"注册请求";
        regis(jsonObj);
    }
}

void ClientHander::login(QJsonObject& obj)
{
    ClientHander* tempHander=nullptr;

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

            }else{
                qDebug()<<"登录成功";
                server->insert_hash(accont,this);

            }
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
void ClientHander::run()
{
    connect(socket,&QTcpSocket::readyRead,this,&ClientHander::do_readyRead);
}
