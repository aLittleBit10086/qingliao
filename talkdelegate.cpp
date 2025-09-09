#include "talkdelegate.h"
#include "talkmodel.h"
#include "talkui.h"

talkDelegate::talkDelegate(QObject *parent)
    : QAbstractItemDelegate{parent}
{}

void talkDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QString text=index.data(talkModel::textRole).toString();
    QByteArray img=index.data(talkModel::imgRole).toByteArray();
    QByteArray avator=index.data(talkModel::avatorRole).toByteArray();
    talkMessage::msgRoles type=static_cast<talkMessage::msgRoles>(index.data(talkModel::typeRole).toInt());

    talkMessage msg(text,img,avator,type);
    talkUi ui(msg);
    painter->save();
    painter->translate(option.rect.topLeft());
    ui.render(painter,QPoint(),QRegion(),QWidget::DrawChildren);
    painter->restore();
}

QSize talkDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QString text=index.data(talkModel::textRole).toString();
    QByteArray img=index.data(talkModel::imgRole).toByteArray();
    QByteArray avator=index.data(talkModel::avatorRole).toByteArray();
    talkMessage::msgRoles type=static_cast<talkMessage::msgRoles>(index.data(talkModel::typeRole).toInt());

    talkMessage msg(text,img,avator,type);

    talkUi ui(msg);
    ui.setMaximumWidth(option.rect.width());
    ui.adjustSize();
    return ui.size();
}

void talkDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(index);
    editor->setGeometry(option.rect);
}
