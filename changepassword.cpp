#include "changepassword.h"
#include "ui_changepassword.h"

changePassword::changePassword(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::changePassword)
{
    ui->setupUi(this);
}

changePassword::~changePassword()
{
    delete ui;
}

QString changePassword::getPassword()
{
    return ui->password->text();
}

QString changePassword::getPassword2()
{
    return ui->password2->text();
}

void changePassword::on_btn_changePassword_clicked()
{
    if(ui->password->text().isEmpty() || ui->password2->text().isEmpty()){
        QMessageBox::critical(this,"error","请输入密码");
        return;
    }
    if(ui->password->text().isEmpty() != ui->password2->text().isEmpty()){
        QMessageBox::critical(this,"error","密码不一致");
        return;
    }
    emit sendChangePassword();
    this->accept();
}

