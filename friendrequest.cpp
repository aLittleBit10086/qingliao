#include "friendrequest.h"
#include "ui_friendrequest.h"

FriendRequest::FriendRequest(QString act)
    : ui(new Ui::FriendRequest)
    , accont(act)
{
    ui->setupUi(this);
    //设置验证器
    QRegularExpression regular("^[0-9]{12}$");
    validator=new QRegularExpressionValidator(regular,this);
    ui->lineEdit_accont->setValidator(validator);
}

FriendRequest::~FriendRequest()
{
    delete ui;
}

void FriendRequest::setAva(QPixmap pic)
{
    ui->avator->setPixmap(pic.scaled(ui->avator->width(),ui->avator->height()));
}

void FriendRequest::setAccont(QString str)
{
    ui->lineEdit_name->setText(str);
}

void FriendRequest::setSignature(QString str)
{
    ui->lineEdit_signature->setText(str);
}

void FriendRequest::displayError(QString error)
{
    QMessageBox::critical(this,"error",error);
}

void FriendRequest::setAddEnabled(bool enabled)
{
    ui->pushButton_2->setEnabled(enabled);
}

void FriendRequest::paintEvent(QPaintEvent *event)
{
    QPainter paint(this);
    QLinearGradient gradient(0,0,this->width(),this->height());
    gradient.setColorAt(0.0, QColor(226, 211, 218));
    gradient.setColorAt(1.0, QColor(216, 217, 232));
    QBrush brush(gradient);
    paint.setBrush(brush);
    paint.drawRect(this->rect());
    QWidget::paintEvent(event);
}

void FriendRequest::on_pushButton_clicked()
{
    if(ui->lineEdit_accont->text().isEmpty()){
        QMessageBox::critical(this,"error","请输入内容");
        return;
    }
    emit searchFriend(ui->lineEdit_accont->text().trimmed());
}


void FriendRequest::on_pushButton_2_clicked()
{
    if(ui->lineEdit_accont->text()==accont){
        QMessageBox::information(this,"提示","不能添加自己");
        return;
    }
    emit addFriend(ui->lineEdit_name->text());
    QMessageBox::information(this,"提示","好友申请已提交");
}

