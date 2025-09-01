#include "registersucess.h"
#include "ui_registersucess.h"

RegisterSucess::RegisterSucess(QString info,QWidget *parent)
    :QWidget(parent)
    ,ui(new Ui::RegisterSucess)
    ,information(info)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    ui->plainTextEdit->setPlainText("您的账号为:"+information+"，请牢记");
}

RegisterSucess::~RegisterSucess()
{
    delete ui;
}

void RegisterSucess::paintEvent(QPaintEvent *event)
{
    QPainter paint(this);
    QLinearGradient gradient(0,0,this->width(),this->height());
    gradient.setColorAt(0.0, QColor(70, 130, 180));
    gradient.setColorAt(0.3, QColor(140, 179, 250));
    gradient.setColorAt(0.6, QColor(170, 200, 252));
    gradient.setColorAt(1.0, QColor(200, 162, 200));
    QBrush brush(gradient);
    paint.setBrush(brush);
    paint.drawRect(this->rect());
    QWidget::paintEvent(event);
}

void RegisterSucess::on_pushButton_clicked()
{
    this->close();
}

