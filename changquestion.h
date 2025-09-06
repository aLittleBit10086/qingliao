#ifndef CHANGQUESTION_H
#define CHANGQUESTION_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class changQuestion;
}

class changQuestion : public QDialog
{
    Q_OBJECT

public:
    explicit changQuestion(QWidget *parent = nullptr);
    ~changQuestion();

    QString getQuestion();
    QString getAnswer();
private slots:
    void on_btn_changeQuestion_clicked();//修改按钮

private:
    Ui::changQuestion *ui;

signals:
    void sendChangeQuesion();
};

#endif // CHANGQUESTION_H
