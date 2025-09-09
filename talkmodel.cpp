#include "talkmodel.h"

talkModel::talkModel(QObject *parent)
    : QAbstractListModel{parent}
{}

int talkModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return message.count();
}

QVariant talkModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid() || index.row()>=message.count())
        return QVariant();
    const talkMessage& msg=message[index.row()];
    switch(role){
    case textRole:
        return msg.text;
        break;
    case imgRole:
        return msg.img;
        break;
    case avatorRole:
        return msg.avator;
        break;
    case typeRole:
        return msg.type;
        break;
    default:
        return QVariant();
    }
}

void talkModel::addMessage(talkMessage& msg)
{
    beginInsertRows(QModelIndex(), message.size(), message.size());
    message.push_back(msg);
    endInsertRows();
}

void talkModel::removeMessage(int row)
{
    beginRemoveRows(QModelIndex(),row,row);
    message.remove(row);
    endRemoveRows();
}

void talkModel::removeAllMessage()
{
    beginRemoveRows(QModelIndex(),0,message.size()-1);
    message.clear();
    endRemoveRows();
}
