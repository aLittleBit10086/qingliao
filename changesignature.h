#ifndef CHANGESIGNATURE_H
#define CHANGESIGNATURE_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class changeSignature;
}

class changeSignature : public QDialog
{
    Q_OBJECT

public:
    explicit changeSignature(QWidget *parent = nullptr);
    ~changeSignature();

    QString getSignature();
private slots:
    void on_btn_changeSignature_clicked();

private:
    Ui::changeSignature *ui;
signals:
    void sendSignature();
};

#endif // CHANGESIGNATURE_H
