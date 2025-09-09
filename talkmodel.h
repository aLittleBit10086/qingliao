#ifndef TALKMODEL_H
#define TALKMODEL_H

#include <QAbstractListModel>
#include "talkmessage.h"
#include <QVector>

class talkModel : public QAbstractListModel
{
public:
    explicit talkModel(QObject *parent = nullptr);
    enum talkRoles{
        textRole=Qt::UserRole+1,
        imgRole,
        nickNameRole,
        avatorRole,
        typeRole
    };
    // QAbstractItemModel interface
public:
    int rowCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;

    void addMessage(talkMessage& msg);
    void removeMessage(int row);
    void removeAllMessage();

private:
    QVector<talkMessage> message;
};

#endif // TALKMODEL_H
