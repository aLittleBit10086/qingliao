#include "friendrequestlistmodel.h"

friendRequestListModel::friendRequestListModel(QObject *parent)
    : QAbstractListModel{parent}
{

}

int friendRequestListModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return message.count();
}

QVariant friendRequestListModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid() || index.row()>=message.count()){
        return QVariant();
    }
    const friendRequestMessage& msg=message[index.row()];
    switch(role){
        case avatorRole:
            return msg.avator;
        break;
        case accontRole:
            return msg.accont;
            break;
        case timeRole:
            return msg.time;
            break;
        case signatureRole:
            return msg.signature;
            break;
        case nicknameRole:
            return msg.nickname;
            break;
        default:
            return QVariant();
            break;
    }
}

void friendRequestListModel::addMessage(friendRequestMessage& msg)
{
    beginInsertRows(QModelIndex(), message.size(), message.size());
    message.push_back(msg);
    endInsertRows();
}

void friendRequestListModel::removeMessage(int row)
{
    beginRemoveRows(QModelIndex(),row,row);
    message.remove(row);
    endRemoveRows();
}

void friendRequestListModel::removeAllMessage()
{
    beginRemoveRows(QModelIndex(),0,message.size()-1);
    message.clear();
    endRemoveRows();
}
