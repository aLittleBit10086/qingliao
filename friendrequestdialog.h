#ifndef FRIENDREQUESTDIALOG_H
#define FRIENDREQUESTDIALOG_H

#include <QDialog>
#include "friendrequestlistmodel.h"
#include "friendrequestlistdelegate.h"

namespace Ui {
class friendRequestDialog;
}

class friendRequestDialog : public QDialog
{
    Q_OBJECT

public:
    explicit friendRequestDialog();
    ~friendRequestDialog();

    void pushBackMessage(friendRequestMessage& msg);
    void setBtnEnabled(bool enabled);
private slots:
    void on_listView_clicked(const QModelIndex &index);

    void on_pushButton_accpet_clicked();

    void on_pushButton_reject_clicked();

private:
    Ui::friendRequestDialog *ui;

    friendRequestListModel* model;//模型
    friendRequestListDelegate* delegate;//代理
signals:
    //同意
    void accepted(QString friendId);
    //拒绝
    void rejected(QString friendId);
};

#endif // FRIENDREQUESTDIALOG_H
