#include "changesignature.h"
#include "ui_changesignature.h"

changeSignature::changeSignature(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::changeSignature)
{
    ui->setupUi(this);
}

changeSignature::~changeSignature()
{
    delete ui;
}

QString changeSignature::getSignature()
{
    return ui->signature->text();
}

void changeSignature::on_btn_changeSignature_clicked()
{
    if(ui->signature->text().isEmpty()){
        QMessageBox::critical(this,"error","请输入个性签名");
        return;
    }
    emit sendSignature();
    this->accept();
}

