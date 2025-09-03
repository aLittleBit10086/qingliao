#include "login.h"
#include "ui_login.h"
#include "register.h"
#include "kuailiaowindow.h"

LogIn::LogIn(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LogIn)
{
    ui->setupUi(this);

    //设置app头像
    setAppPicture();
    //设置app背景渐变
    setAppGradient();
    //设置验证器
    setRegularExpression();
    //连接服务端
    socket=new QTcpSocket();
    tcpConnect();
}

LogIn::~LogIn()
{
    if(registerSucess!=nullptr)
        delete registerSucess;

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

void LogIn::setRegularExpression()
{
    QRegularExpression regular("^[a-zA-Z0-9]{1,12}$");
    LogIn::validator=new QRegularExpressionValidator(regular,this);
    ui->lineEdit_accont->setValidator(validator);
    ui->lineEdit_password->setValidator(validator);
}

bool LogIn::tcpConnect()
{
    if(socket->state()!= QAbstractSocket::ConnectedState)
    {
        socket->connectToHost("192.168.2.215",60000);
        if(socket->waitForConnected(2000)){
            connect(socket,&QTcpSocket::readyRead,this,&LogIn::do_readyRead);
            return true;
        }
        else
            return false;
    }else if(socket->state() == QAbstractSocket::ConnectedState)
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
    QString password=ui->lineEdit_password->text();
    if(accont.isEmpty() || password.isEmpty()){
        QMessageBox::critical(this,"error","请输入账号或密码");
        return;
    }
    //向服务端传数据，验证账号密码
    if(!tcpConnect()){
        QMessageBox::critical(this,"error","连接服务端失败");
        return;
    }
    //向服务端发数据
    jsonObj=QJsonObject();
    jsonObj["hint"]="login";
    jsonObj["accont"]=accont;
    jsonObj["password"]=password;
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();

    this->setEnabled(false);
}


void LogIn::on_pushButton_register_clicked()//注册
{
    Register regis(this);//注册界面
    int status=regis.exec();

    if(status!=QDialog::Accepted){
        qDebug()<<"退出注册";
        return;
    }
    if(!tcpConnect()){
        QMessageBox::critical(this,"error","连接服务端失败");
        return;
    }
    //注册成功
    //提取账号的头像数据
    QPixmap pic=regis.getAvator();
    QBuffer buffer(&array);
    if(!buffer.open(QIODevice::WriteOnly)){
        qDebug()<<"无法打开缓冲区";
        return;
    }
    bool saved=false;
    if(regis.getPicType()=="PNG")
        saved=pic.save(&buffer,"PNG",0);
    else if(regis.getPicType()=="BMP")
        saved=pic.save(&buffer,"BMP",0);
    if(regis.getPicType()=="JPG")
        saved=pic.save(&buffer,"JPG",0);
    else if(regis.getPicType()=="JPEG")
        saved=pic.save(&buffer,"JPEG",0);

    if(saved==false){
        qDebug()<<"写入图片数据失败";
        return;
    }
    buffer.close();
    //向服务端传入注册的账号数据，让服务端存入数据库
    jsonObj=QJsonObject();
    jsonObj["hint"]="register";
    jsonObj["password"]=regis.getPassword();
    jsonObj["avatar"]=QString(array.toBase64());
    jsonObj["nickname"]=regis.getNickname();
    jsonObj["sex"]=regis.getSex();
    jsonObj["question"]=regis.getQuestion();
    jsonObj["answer"]=regis.getAnswer();
    jsonDoc=QJsonDocument(jsonObj);
    array=jsonDoc.toJson();
    socket->write(array);
    socket->flush();

    qDebug()<<"成功注册"<<jsonObj["hint"];

}


void LogIn::do_readyRead()
{
    array=socket->readAll();
    jsonDoc=QJsonDocument::fromJson(array);
    jsonObj=jsonDoc.object();
    if(jsonObj.isEmpty()){
        qDebug()<<"空数据";
        return;
    }else if(jsonObj["hint"]=="loginFailed"){
        //登陆失败
        QMessageBox::information(this,"title","请检查账号或密码");
        this->setEnabled(true);
    }else if(jsonObj["hint"]=="loginSucessed"){
        //登陆成功
        this->disconnect();
        //创建快聊主界面
        kuaiLiaoWindow* klWindow=new kuaiLiaoWindow(jsonObj["accont"].toString(),socket);
        klWindow->setAttribute(Qt::WA_DeleteOnClose);
        klWindow->show();

        this->close();
    }else if(jsonObj["hint"]=="registerFailed"){
        //注册失败
        QMessageBox::information(this,"title","注册失败");
    }else if(jsonObj["hint"]=="registerSucessed"){
        //注册成功
        registerSucess = new RegisterSucess(jsonObj["accont"].toString(),this);
        //居中显示
        int x=(this->width()-registerSucess->width())/2;
        int y=(this->height()-registerSucess->height())/2;
        registerSucess->move(x,y);
        registerSucess->show();
    }
}

