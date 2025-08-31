#include "login.h"
#include "ui_login.h"

LogIn::LogIn(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LogIn)
{
    ui->setupUi(this);

    //设置app头像
    setAppPicture();
    //设置app背景渐变
    setAppGradient();


}

LogIn::~LogIn()
{
    delete ui;
}

void LogIn::setAppPicture()
{
    QPixmap pixmap;
    pixmap.load(":/pics/pictures/kuailiao.png");
    ui->lab_appPicture->setPixmap(pixmap.scaled(ui->lab_appPicture->width(),ui->lab_appPicture->height()));
}

void LogIn::setAppGradient()
{
    //启动定时器
    gradient_timer.setInterval(50);
    connect(&gradient_timer,&QTimer::timeout,this,&LogIn::gradient_timer_TimeOut);
    gradient_timer.start();
}

bool LogIn::tcpConnect()
{
    if(socket.state()!= QAbstractSocket::ConnectedState)
    {
        socket.connectToHost("192.168.2.215",60000);
        if(socket.waitForConnected(2000)){
            connect(&socket,&QTcpSocket::readyRead,this,&LogIn::do_readyRead);
            connect(&socket,&QTcpSocket::connected,this,&LogIn::do_connected);
            return true;
        }
        else
            return false;
    }else if(socket.state() == QAbstractSocket::ConnectedState)
        return true;
}

void LogIn::gradient_timer_TimeOut()
{
    gradient_offset+=5;
    if(gradient_offset>=this->height()*2)
        gradient_offset=0;
    this->update();
}

void LogIn::paintEvent(QPaintEvent *event)
{
    QPainter paint(this);
    QLinearGradient gradient(0,0,this->width(),this->height()+gradient_offset);
    gradient.setColorAt(0.0, QColor(70, 130, 180));
    gradient.setColorAt(0.3, QColor(100, 149, 237));
    gradient.setColorAt(0.6, QColor(173, 216, 230));
    gradient.setColorAt(1.0, QColor(200, 162, 200));
    QBrush brush(gradient);
    paint.setBrush(brush);
    paint.drawRect(this->rect());
    QWidget::paintEvent(event);
}

void LogIn::on_pushButton_login_clicked()
{
    QString accont=ui->lineEdit_accont->text();
    QString password=ui->lineEdit_accont->text();
    if(accont.isEmpty() || password.isEmpty()){
        QMessageBox::critical(this,"error","请输入账号或密码");
        return;
    }
    //向服务端传数据，验证账号密码
    if(tcpConnect()){//向服务端发数据
        QString accont=ui->lineEdit_accont->text();
        QString password=ui->lineEdit_password->text();
        jsonObj["hint"]="login";
        jsonObj["accont"]=accont;
        jsonObj["password"]=password;
        jsonDoc=QJsonDocument(jsonObj);
        array=jsonDoc.toJson();
        socket.write(array);
        socket.flush();
        array.clear();
    }else{
        QMessageBox::critical(this,"error","连接服务端失败");
    }
}

void LogIn::do_readyRead()
{
    array=socket.readAll();
    jsonDoc=QJsonDocument::fromJson(array);
    jsonObj=jsonDoc.object();
    if(jsonObj.isEmpty()){
        qDebug()<<"空数据";
        return;
    }
    else if(jsonObj["hint"]=="loginFailed"){//登陆失败
        QMessageBox::information(this,"title","请检查账号或密码");
    }
}

void LogIn::do_connected()
{
    this->setEnabled(false);
}

