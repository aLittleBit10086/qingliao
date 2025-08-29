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

void LogIn::gradient_timer_TimeOut()
{
    gradient_offset+=1;
    if(gradient_offset>=this->height())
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
    gradient.setColorAt(1.0, QColor(240, 248, 255));
    QBrush brush(gradient);
    paint.setBrush(brush);
    paint.drawRect(this->rect());
    QWidget::paintEvent(event);
}
