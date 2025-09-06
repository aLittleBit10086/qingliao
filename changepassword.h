#ifndef CHANGEPASSWORD_H
#define CHANGEPASSWORD_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class changePassword;
}

class changePassword : public QDialog
{
    Q_OBJECT

public:
    explicit changePassword(QWidget *parent = nullptr);
    ~changePassword();

    QString getPassword();
    QString getPassword2();

private slots:
    void on_btn_changePassword_clicked();

private:
    Ui::changePassword *ui;
signals:
    void sendChangePassword();
};

#endif // CHANGEPASSWORD_H
