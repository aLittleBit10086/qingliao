#ifndef FRIENDREQUESTMESSAGE_H
#define FRIENDREQUESTMESSAGE_H
#include <QString>
#include <QByteArray>
#include <QDateTime>

class friendRequestMessage
{
public:
    friendRequestMessage(QByteArray ava,QString acct,QDateTime t,QString sign,QString nick);

    QByteArray avator;
    QString accont;
    QDateTime time;
    QString signature;
    QString nickname;
};

#endif // FRIENDREQUESTMESSAGE_H
