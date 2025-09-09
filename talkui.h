#ifndef TALKUI_H
#define TALKUI_H

#include <QWidget>
#include "talkmessage.h"
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>

class talkUi : public QWidget
{
    Q_OBJECT
public:
    explicit talkUi(talkMessage msg,QWidget *parent = nullptr);

    void creatUi();
    QLabel* creatText();
    QLabel* creatImg();
    QLabel* creatAvator();
private:
    talkMessage message;
signals:
};

#endif // TALKUI_H
