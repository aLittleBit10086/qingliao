#ifndef USERMAINWINDOW_H
#define USERMAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class userMainWindow;
}
QT_END_NAMESPACE

class userMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    userMainWindow(QWidget *parent = nullptr);
    ~userMainWindow();

private:
    Ui::userMainWindow *ui;
};
#endif // USERMAINWINDOW_H
