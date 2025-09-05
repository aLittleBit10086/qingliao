#ifndef FRIENDREQUEST_H
#define FRIENDREQUEST_H

#include <QWidget>
#include <QPainter>
#include <QBrush>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

namespace Ui {
class FriendRequest;
}

class FriendRequest : public QWidget
{
    Q_OBJECT

public:
    explicit FriendRequest(QString act);
    ~FriendRequest();

    void setAva(QPixmap pic);//设置头像
    void setAccont(QString str);//设置账号
    void setSignature(QString str);//设置个性签名
    void displayError(QString error);//显示报错
    void setAddEnabled(bool enabled);//设置添加好友的使能状态

private:
    Ui::FriendRequest *ui;

    QRegularExpressionValidator* validator=nullptr;
    QString accont;
protected:
    void paintEvent(QPaintEvent *event) override;
private slots:
    void on_pushButton_clicked();//搜索好友

    void on_pushButton_2_clicked();//添加好友

signals:
    void searchFriend(QString accont);
    void addFriend(QString accont);
};


#endif // FRIENDREQUEST_H
