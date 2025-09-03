#include "kuailiaowindow.h"
#include "ui_kuailiaowindow.h"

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
}
kuaiLiaoWindow::~kuaiLiaoWindow()
{
    if(socket!=nullptr)
        socket->disconnectFromHost();
    delete ui;
    delete socket;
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
    qDebug()<<"array:"<<array;
    if(jsonObj["hint"]=="avaSucessed"){//获取头像成功
        //设置头像
        qDebug()<<"array:"<<"获取头像成功";
        QByteArray avaArray=jsonObj["avatar"].toString().toUtf8();
        QPixmap pic;
        pic.loadFromData(QByteArray::fromBase64(avaArray));
        ui->avatar->setPixmap(pic.scaled(ui->avatar->width(),ui->avatar->height()));

    }else if(jsonObj["hint"]=="kick"){
        jsonObj["hint"]="kickSucessed";
        jsonObj["accont"]=accont;
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket->write(array);
        socket->flush();
        this->close();
        QMessageBox::critical(this,"error",jsonObj["accont"].toString()+"已有人登录");
    }
}

void kuaiLiaoWindow::insertHash()
{
    jsonObj["hint"]="insertHash";
    jsonObj["accont"]=accont;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();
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

void kuaiLiaoWindow::on_pushButton_contact_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void kuaiLiaoWindow::on_pushButton_message_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void kuaiLiaoWindow::on_pushButton_4_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}

