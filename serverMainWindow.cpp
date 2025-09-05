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
        queryStr="SELECT friendship_id,user_id,friend_id FROM Friends;";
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
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectItems);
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

        QWriteLocker wLock(&lock);
        QList<ClientHander*> allHandlers = clientHander.values();
        for(ClientHander* handler : allHandlers){
            handler->getSocket()->disconnectFromHost(); // 强制断开客户端连接
            delete handler; // 销毁处理实例（会触发连接释放）
        }
        clientHander.clear(); // 清空哈希表

        qDebug()<<"服务器已关闭";
    }
}


void serverMainWindow::do_newConnection()
{
    //与客户端获取连接
    if(tcpServer.hasPendingConnections()){
        qDebug()<<"开始响应客户端";
        // tcpSocket=tcpServer.nextPendingConnection();//成功获取连接
        QTcpSocket* newSocket=tcpServer.nextPendingConnection();
        ClientHander* hander=new ClientHander(newSocket,this,pool);//客户端响应程序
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
        ClientHander* temp=clientHander.value(accont);
        clientHander.remove(accont);
        delete temp;
        qDebug()<<accont<<"的响应线程已消失";
    }
}

void serverMainWindow::on_comboBox_currentIndexChanged(int index)
{
    if(index==0)
        showDatabase("Users");
    else if(index==1)
        showDatabase("Friends");
    else if(index==2)
        showDatabase("FriendRequests");
    else if(index==3)
        showDatabase("Messages");
}


void serverMainWindow::on_pushButton_refresh_clicked()
{
    on_comboBox_currentIndexChanged(ui->comboBox->currentIndex());
}

