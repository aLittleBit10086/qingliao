#include "friendrequestdialog.h"
#include "ui_friendrequestdialog.h"


friendRequestDialog::friendRequestDialog()
    : ui(new Ui::friendRequestDialog)
{
    ui->setupUi(this);
    model=new friendRequestListModel(this);
    delegate=new friendRequestListDelegate(this);
    ui->listView->setModel(model);
    ui->listView->setItemDelegate(delegate);

    setBtnEnabled(false);
}

friendRequestDialog::~friendRequestDialog()
{
    delete ui;
}

void friendRequestDialog::pushBackMessage(friendRequestMessage &msg)
{
    model->addMessage(msg);
}

void friendRequestDialog::setBtnEnabled(bool enabled)
{
    ui->pushButton_accpet->setEnabled(enabled);
    ui->pushButton_reject->setEnabled(enabled);
}

void friendRequestDialog::on_listView_clicked(const QModelIndex &index)
{
    QPixmap pic;
    pic.loadFromData(index.data(friendRequestListModel::avatorRole).toByteArray());
    ui->avator->setPixmap(pic.scaled(ui->avator->width(),ui->avator->height()));

    ui->lineEdit_name->setText(index.data(friendRequestListModel::accontRole).toString());

    ui->lineEdit_signature->setText(index.data(friendRequestListModel::signatureRole).toString());

    setBtnEnabled(true);
}


void friendRequestDialog::on_pushButton_accpet_clicked()//同意
{
    emit accepted(ui->lineEdit_name->text());
    model->removeMessage(ui->listView->currentIndex().row());

    setBtnEnabled(false);
}


void friendRequestDialog::on_pushButton_reject_clicked()//拒绝
{
    emit rejected(ui->lineEdit_name->text());
    model->removeMessage(ui->listView->currentIndex().row());

    setBtnEnabled(false);
}

