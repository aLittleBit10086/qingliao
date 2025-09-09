#include "talkui.h"

talkUi::talkUi(talkMessage msg,QWidget *parent)
    : QWidget{parent}
    , message(msg)
{
    this->setMinimumWidth(470);
    creatUi();
}

void talkUi::creatUi()
{
    QHBoxLayout* main=new QHBoxLayout(this);
    QVBoxLayout* content=new QVBoxLayout;

    QLabel* text=creatText();
    QLabel* img=creatImg();
    QLabel* avator=creatAvator();

    if(message.type==talkMessage::user){
        main->addStretch();
        content->addWidget(text,0,Qt::AlignRight);
        content->addWidget(img,0,Qt::AlignRight);
        main->addLayout(content);
        main->addWidget(avator);
    }else if(message.type==talkMessage::_friend){
        main->addWidget(avator);
        content->addWidget(text,0,Qt::AlignLeft);
        content->addWidget(img,0,Qt::AlignLeft);
        main->addLayout(content);
    }
    setLayout(main);
}

QLabel *talkUi::creatText()
{
    QLabel* temp=new QLabel(message.text);
    temp->setStyleSheet("border-radius: 10px;");
    return temp;
}

QLabel *talkUi::creatImg()
{
    QLabel* temp=new QLabel();
    temp->setStyleSheet("border:0px solid black;");
    QPixmap pic;
    pic.loadFromData(message.img);
    temp->setPixmap(pic);
    return temp;
}

QLabel *talkUi::creatAvator()
{
    QLabel* temp=new QLabel();
    temp->setStyleSheet("border:1px solid black;");
    temp->setFixedSize(50, 50);
    QPixmap pic;
    pic.loadFromData(message.avator);
    temp->setPixmap(pic.scaled(temp->width(),temp->height()));
    return temp;
}
