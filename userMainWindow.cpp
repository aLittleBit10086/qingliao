#include "userMainWindow.h"
#include "ui_userMainWindow.h"

userMainWindow::userMainWindow(QWidget *parent)
    : QMainWindow(parent)
    ,ui(new Ui::userMainWindow)
{
    ui->setupUi(this);
}

userMainWindow::~userMainWindow()
{
    delete ui;
}
