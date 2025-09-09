#ifndef TALKMESSAGE_H
#define TALKMESSAGE_H
#include <QString>
#include <QByteArray>

class talkMessage
{
public:
    enum msgRoles{
        user,
        _friend
    };
    talkMessage(QString txt,QByteArray img,QByteArray ava,msgRoles tp);
    QString text;
    QByteArray img;
    QByteArray avator;
    msgRoles type;
};

#endif // TALKMESSAGE_H
