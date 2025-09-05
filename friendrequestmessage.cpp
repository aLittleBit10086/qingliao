#include "friendrequestmessage.h"

friendRequestMessage::friendRequestMessage(QByteArray ava,QString acct,QDateTime t,QString sign,QString nick="")
    : avator(ava)
    ,accont(acct)
    ,time(t)
    ,signature(sign)
    ,nickname(nick)
{}
