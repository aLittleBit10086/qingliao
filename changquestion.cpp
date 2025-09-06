#include "changquestion.h"
#include "ui_changquestion.h"

changQuestion::changQuestion(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::changQuestion)
{
    ui->setupUi(this);
}

changQuestion::~changQuestion()
{
    delete ui;
}

QString changQuestion::getQuestion()
{
    return ui->question->text();
}

QString changQuestion::getAnswer()
{
    return ui->answer->text();
}

void changQuestion::on_btn_changeQuestion_clicked()
{
    QString ques=ui->question->text();
    QString ans=ui->answer->text();
    if(ques.isEmpty() || ans.isEmpty()){
        QMessageBox::critical(this,"error","问题或答案为空");
        return;
    }
    emit sendChangeQuesion();
    this->accept();
}

