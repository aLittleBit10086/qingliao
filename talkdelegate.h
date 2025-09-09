#ifndef TALKDELEGATE_H
#define TALKDELEGATE_H

#include <QAbstractItemDelegate>
#include <QPainter>

class talkDelegate : public QAbstractItemDelegate
{
public:
    explicit talkDelegate(QObject *parent = nullptr);

    // QAbstractItemDelegate interface
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};



#endif // TALKDELEGATE_H
