#ifndef FRIENDREQUESTUI_H
#define FRIENDREQUESTUI_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include "friendrequestmessage.h"
class friendRequestUi : public QWidget
{
    Q_OBJECT
public:
    explicit friendRequestUi(friendRequestMessage msg,QWidget *parent = nullptr);

    void creatUi();
    QLabel* creatAvator();
    QLabel* creatAccont();
    QLabel* creatTime();
    QLabel* creatNickname();
private:
    friendRequestMessage message;
signals:
};

#endif // FRIENDREQUESTUI_H
