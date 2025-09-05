#ifndef FRIENDREQUESTMESSAGE_H
#define FRIENDREQUESTMESSAGE_H
#include <QString>
#include <QByteArray>
#include <QDateTime>

class friendRequestMessage
{
public:
    friendRequestMessage(QByteArray ava,QString acct,QDateTime t,QString sign);

    QByteArray avator;
    QString accont;
    QDateTime time;
    QString signature;
};

#endif // FRIENDREQUESTMESSAGE_H
