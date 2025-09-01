#include "register.h"
#include "ui_register.h"

Register::Register(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Register)
{
    ui->setupUi(this);
    //设置渐变
    setAppGradient();
    //设置验证器
    setRegularExpression();
}

Register::~Register()
{
    delete ui;
}
//设置渐变
void Register::setAppGradient()
{
    //启动定时器
    gradient_timer.setInterval(50);
    connect(&gradient_timer,&QTimer::timeout,this,&Register::gradient_timer_TimeOut);
    gradient_timer.start();
}

void Register::gradient_timer_TimeOut()
{
    gradient_offset+=5;
    if(gradient_offset>=this->height()*2)
        gradient_offset=0;
    this->update();
}

void Register::paintEvent(QPaintEvent *event)
{
    QPainter paint(this);
    QLinearGradient gradient(0,0,this->width(),this->height()+gradient_offset);
    gradient.setColorAt(0.0, QColor(70, 130, 180));
    gradient.setColorAt(0.3, QColor(140, 179, 250));
    gradient.setColorAt(0.6, QColor(170, 200, 252));
    gradient.setColorAt(1.0, QColor(200, 162, 200));
    QBrush brush(gradient);
    paint.setBrush(brush);
    paint.drawRect(this->rect());
    QDialog::paintEvent(event);
}
//判断注册是否可用
void Register::isRegisEnabled()
{
    if( isAvatorSet && !ui->nickName->text().isEmpty() && !ui->password->text().isEmpty()
        &&!ui->password_confirm->text().isEmpty() && !ui->sex->text().isEmpty()
        &&!ui->question->text().isEmpty() && !ui->answer->text().isEmpty() )
    {
        ui->btn_register->setEnabled(true);
    }else{
        ui->btn_register->setEnabled(false);
    }
}

void Register::setRegularExpression()
{
    QRegularExpression regular("^[a-zA-Z0-9]{1,12}$");
    validator=new QRegularExpressionValidator(regular,this);
    ui->password->setValidator(validator);
    ui->password_confirm->setValidator(validator);

    regular=QRegularExpression("^(男|女|其他)$");
    validatorSex=new QRegularExpressionValidator(regular,this);
    ui->sex->setValidator(validatorSex);
}

void Register::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton && ui->avator->underMouse()){
        qDebug()<<"pic点击";
        QString pic=QFileDialog::getOpenFileName(this,"选择头像",QDir::currentPath(),
                                               "JPG(*.jpg *.jpeg);;PNG(*.png);;BMP(*.bmp)");
        if(pic.isEmpty()){
         qDebug()<<"选择的图片路径为空";
            return;
        }
        QPixmap picture(pic);
        ui->avator->setPixmap(picture.scaled( ui->avator->width(),ui->avator->height() ));
        isAvatorSet=true;
        QFileInfo info(pic);
        picType=info.suffix().toUpper();
        isRegisEnabled();
    }
}

void Register::on_nickName_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    isRegisEnabled();
}

void Register::on_password_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    isRegisEnabled();
}

void Register::on_password_confirm_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    isRegisEnabled();
}

void Register::on_sex_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    isRegisEnabled();
}

void Register::on_question_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    isRegisEnabled();
}

void Register::on_answer_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    isRegisEnabled();
}

//注册
void Register::on_btn_register_clicked()
{
    if(ui->password->text()!=ui->password_confirm->text()){
        QMessageBox::information(this,"提示","两次密码输入不一致");
        return;
    }
    this->accept();
}


//获取注册信息
QPixmap Register::getAvator()
{
    QPixmap pic=ui->avator->pixmap();
    return pic;
}

QString Register::getNickname()
{
    return ui->nickName->text();
}

QString Register::getPassword()
{
    return ui->password->text();
}

QString Register::getSex()
{
    return ui->sex->text();
}

QString Register::getQuestion()
{
    return ui->question->text();
}

QString Register::getAnswer()
{
    return ui->answer->text();
}

QString Register::getPicType()
{
    return picType;
}
