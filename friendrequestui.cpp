#include "friendrequestui.h"

friendRequestUi::friendRequestUi(friendRequestMessage msg,QWidget *parent)
    : QWidget{parent}
    , message(msg)
{
    creatUi();
}

void friendRequestUi::creatUi()
{
    QHBoxLayout* main=new QHBoxLayout(this);
    QVBoxLayout* content=new QVBoxLayout();

    QLabel* avator=creatAvator();
    QLabel* accont=creatAccont();
    QLabel* time=creatTime();
    QLabel* nick=creatNickname();

    main->addWidget(avator);
    content->addWidget(nick);
    content->addWidget(accont);
    content->addWidget(time);
    main->addLayout(content);

    setLayout(main);
}

QLabel *friendRequestUi::creatAvator()
{
    QLabel* ava=new QLabel();
    ava->setStyleSheet("border:1px solid black;");
    ava->setFixedSize(50, 50);
    QPixmap pic;
    pic.loadFromData(message.avator);
    ava->setPixmap(pic.scaled(ava->width(),ava->height()));
    return ava;
}

QLabel *friendRequestUi::creatAccont()
{
    QLabel* acct=new QLabel(message.accont);
    acct->setStyleSheet("border-radius: 10px;");
    return acct;
}

QLabel *friendRequestUi::creatTime()
{
    QLabel* t=new QLabel(message.time.toString("HH:mm"));
    QFont font=t->font();
    font.setPointSize(8);
    t->setFont(font);
    t->setStyleSheet("color: #888888;");
    return t;
}

QLabel* friendRequestUi::creatNickname(){
    QLabel* nickname=new QLabel(message.nickname);
    nickname->setStyleSheet("border-radius: 10px;");
    return nickname;
}
