#ifndef REGISTERSUCESS_H
#define REGISTERSUCESS_H

#include <QWidget>
#include <QPainter>
#include <QBrush>
#include <QLinearGradient>

namespace Ui {
class RegisterSucess;
}

class RegisterSucess : public QWidget
{
    Q_OBJECT

public:
    explicit RegisterSucess(QString info,QWidget *parent = nullptr);
    ~RegisterSucess();

private:
    Ui::RegisterSucess *ui;
    QString information="";
    // QWidget interface
protected:
    void paintEvent(QPaintEvent *event) override;
private slots:
    void on_pushButton_clicked();
};



#endif // REGISTERSUCESS_H
