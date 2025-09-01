#ifndef REGISTER_H
#define REGISTER_H

#include <QDialog>
#include <QTimer>
#include <QLinearGradient>
#include <QPainter>
#include <QFileDialog>
#include <QDir>
#include <QMouseEvent>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QFileInfo>

namespace Ui {
class Register;
}

class Register : public QDialog
{
    Q_OBJECT

public:
    explicit Register(QWidget *parent = nullptr);
    ~Register();

    void setAppGradient();//设置渐变
    void gradient_timer_TimeOut();
    void isRegisEnabled();//判断注册是否可用
    void setRegularExpression();//设置验证器
    //获取注册信息
    QPixmap getAvator();
    QString getNickname();
    QString getPassword();
    QString getSex();
    QString getQuestion();
    QString getAnswer();
    QString getPicType();
private:
    Ui::Register *ui;

    QTimer gradient_timer;
    int gradient_offset=0;//渐变偏移量
    bool isAvatorSet=false;//判断是否选择头像
    QString picType="";//图片格式
    QRegularExpressionValidator* validator=nullptr;
    QRegularExpressionValidator* validatorSex=nullptr;
    // QWidget interface

private slots:

    // QWidget interface
    void on_nickName_textChanged(const QString &arg1);

    void on_password_textChanged(const QString &arg1);

    void on_password_confirm_textChanged(const QString &arg1);

    void on_sex_textChanged(const QString &arg1);

    void on_question_textChanged(const QString &arg1);

    void on_answer_textChanged(const QString &arg1);

    void on_btn_register_clicked();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;//选择头像
};




#endif // REGISTER_H
