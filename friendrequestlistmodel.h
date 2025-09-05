#ifndef FRIENDREQUESTLISTMODEL_H
#define FRIENDREQUESTLISTMODEL_H

#include <QAbstractListModel>
#include <QObject>
#include <QVector>
#include "friendrequestmessage.h"

class friendRequestListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit friendRequestListModel(QObject *parent = nullptr);
    enum listRoles{
        avatorRole=Qt::UserRole+1,
        accontRole,
        timeRole,
        signatureRole,
        nicknameRole
    };

public:
    int rowCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;

    void addMessage(friendRequestMessage& msg);
    void removeMessage(int row);
    void removeAllMessage();
private:
    QVector<friendRequestMessage> message;
};


#endif // FRIENDREQUESTLISTMODEL_H
