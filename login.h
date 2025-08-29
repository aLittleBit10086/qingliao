#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QLinearGradient>
#include <QTimer>
#include <QPainter>
#include <QBrush>

namespace Ui {
class LogIn;
}

class LogIn : public QWidget
{
    Q_OBJECT

public:
    explicit LogIn(QWidget *parent = nullptr);
    ~LogIn();

    void setAppPicture();//设置app头像

    void setAppGradient();//设置背景渐变

private:
    Ui::LogIn *ui;

    QTimer gradient_timer;
    int gradient_offset=0;

private slots:
    void gradient_timer_TimeOut();

    // QWidget interface
protected:
    void paintEvent(QPaintEvent *event) override;
};


#endif // LOGIN_H
