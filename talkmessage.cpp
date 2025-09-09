#include "talkmessage.h"

talkMessage::talkMessage(QString txt,QByteArray img,QByteArray ava,msgRoles tp)
    : text(txt)
    , img(img)
    , avator(ava)
    , type(tp)
{}
