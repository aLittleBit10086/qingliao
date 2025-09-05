#ifndef FRIENDREQUESTLISTDELEGATE_H
#define FRIENDREQUESTLISTDELEGATE_H

#include <QAbstractItemDelegate>
#include <QPainter>

class friendRequestListDelegate : public QAbstractItemDelegate
{
public:
    explicit friendRequestListDelegate(QObject *parent = nullptr);

    // QAbstractItemDelegate interface
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

    // QAbstractItemDelegate interface
public:
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};




#endif // FRIENDREQUESTLISTDELEGATE_H
