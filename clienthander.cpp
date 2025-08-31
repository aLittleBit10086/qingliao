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

void ClientHander::do_readyRead()
{
    //获取客户端数据
    array=socket->readAll();
    jsonDoc=QJsonDocument::fromJson(array);
    jsonObj=jsonDoc.object();
    if(jsonObj.isEmpty())
        return;

    if(jsonObj["hint"]=="login"){//客户端登录请求
        login(jsonObj);
    }
}

void ClientHander::login(QJsonObject obj)
{
    ClientHander* tempHander=nullptr;

    QString accont=jsonObj["accont"].toString();
    QString password=jsonObj["password"].toString();
    query.prepare("SELECT COUNT(*) FROM Users WHERE qq_number=:qq AND password=:passwd;");
    query.bindValue(":qq",accont);
    query.bindValue(":passwd",password);
    if(query.exec()){
        query.next();
        if(query.value(0).toInt()==1){//登陆成功
            QWriteLocker wLock(&lock);
            tempHander=server->contain_hash(accont);
            if(tempHander!=nullptr)
                server->insert_hash(accont,this);
        }else{//登陆失败
            jsonObj["hint"]="loginFailed";
            jsonObj["accont"]=accont;
            jsonObj["password"]=password;
            jsonDoc=QJsonDocument(jsonObj);
            array=jsonDoc.toJson();
            socket->write(array);
            socket->flush();
            array.clear();
        }
        }else{
            qDebug()<<"sql语句运行失败";
        }
}
void ClientHander::run()
{
    connect(socket,&QTcpSocket::readyRead,this,&ClientHander::do_readyRead);
}
