#include "serverMainWindow.h"
#include "ui_serverMainWindow.h"
#include "clienthander.h"

serverMainWindow::serverMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::serverMainWindow)
{
    ui->setupUi(this);

    connectDatabase();//获取一个数据库连接

    showDatabase("Users");//更新表格

}

serverMainWindow::~serverMainWindow()
{
    connectionPool* pool=connectionPool::getInstanse();
    pool->releaseConnection(db);
    delete ui;
}

void serverMainWindow::connectDatabase()
{
    pool=connectionPool::getInstanse();//获取连接池类实例
    serverMainWindow::db=pool->getConnection();//取出连接池的一个数据库连接
    if(!db.isValid()){
        qDebug()<<"此连接不可用";
        return;
    }else{
        qDebug()<<"连接成功";
    }
}

void serverMainWindow::showDatabase(QString table)
{
    QString queryStr;
    if(table=="Users")
        queryStr="SELECT qq_number,password,nickname,signature,gender,question,answer FROM Users;";
    else if(table=="Friends")
        queryStr="SELECT friendship_id user_id,friend_id,FROM Friends;";
    else if(table=="FriendRequests")
        queryStr="SELECT * FROM FriendRequests;";
    else if(table=="Messages")
        queryStr="SELECT * FROM Messages;";

    serverMainWindow::tableModel.setQuery(queryStr,serverMainWindow::db);
    if(tableModel.lastError().isValid()){
        qDebug()<<"加载失败"<<tableModel.lastError().text();
        return;
    }
    ui->tableView->setModel(&tableModel);
}

void serverMainWindow::on_pushButton_startServer_clicked()
{
    QString text=ui->pushButton_startServer->text();
    if(text=="开启服务器"){//开启服务器
        ui->pushButton_startServer->setText("关闭服务器");
        bool listen=tcpServer.listen(QHostAddress::Any,60000);
        if(!listen)//监听失败
            return;
        connect(&tcpServer,&QTcpServer::newConnection,this,&serverMainWindow::do_newConnection);
        qDebug()<<"服务器已开启";
    }else if(text=="关闭服务器"){//关闭服务器
        ui->pushButton_startServer->setText("开启服务器");
        tcpServer.close();
        qDebug()<<"服务器已关闭";
    }
}


void serverMainWindow::do_newConnection()
{
    //与客户端获取连接
    if(tcpServer.hasPendingConnections()){
        qDebug()<<"开始响应客户端";
        tcpSocket=tcpServer.nextPendingConnection();//成功获取连接
        ClientHander* hander=new ClientHander(tcpSocket,this,pool);//客户端响应程序
        hander->start();
    }

}

void serverMainWindow::insert_hash( QString qq_num,ClientHander *hand)
{
    QWriteLocker wLock(&lock);
    clientHander.insert(qq_num,hand);
}

ClientHander *serverMainWindow::contain_hash(QString accont)
{
    QReadLocker rLock(&lock);
    bool have=clientHander.contains(accont);
    if(have)
        return clientHander.value(accont);
    else
        return nullptr;
}

void serverMainWindow::remove_hash(QString accont)
{
    QWriteLocker rLock(&lock);
    if(clientHander.contains(accont)){
        clientHander.remove(accont);
        qDebug()<<accont<<"的响应进程已消失";
    }
}
