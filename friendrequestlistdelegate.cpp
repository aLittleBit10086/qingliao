#include "friendrequestlistdelegate.h"
#include "friendrequestlistmodel.h"
#include "friendrequestui.h"

friendRequestListDelegate::friendRequestListDelegate(QObject *parent)
    : QAbstractItemDelegate{parent}
{

}

void friendRequestListDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QByteArray avator=index.data(friendRequestListModel::avatorRole).toByteArray();
    QString accont=index.data(friendRequestListModel::accontRole).toString();
    QDateTime time=index.data(friendRequestListModel::timeRole).toDateTime();
    QString nick=index.data(friendRequestListModel::nicknameRole).toString();
    friendRequestMessage msg(avator,accont,time,"",nick);
    friendRequestUi ui(msg);

    painter->save();
    painter->translate(option.rect.topLeft());
    ui.render(painter,QPoint(),QRegion(),QWidget::DrawChildren);
    painter->restore();
}

QSize friendRequestListDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QByteArray avator=index.data(friendRequestListModel::avatorRole).toByteArray();
    QString accont=index.data(friendRequestListModel::accontRole).toString();
    QDateTime time=index.data(friendRequestListModel::timeRole).toDateTime();
    QString nick=index.data(friendRequestListModel::nicknameRole).toString();

    friendRequestMessage msg(avator,accont,time,"",nick);
    friendRequestUi ui(msg);
    ui.setMaximumWidth(option.rect.width());
    ui.adjustSize();
    return ui.size();

}
void friendRequestListDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

