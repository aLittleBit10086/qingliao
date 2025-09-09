QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    changepassword.cpp \
    changesignature.cpp \
    changquestion.cpp \
    friendrequest.cpp \
    friendrequestdialog.cpp \
    friendrequestlistdelegate.cpp \
    friendrequestlistmodel.cpp \
    friendrequestmessage.cpp \
    friendrequestui.cpp \
    kuailiaowindow.cpp \
    login.cpp \
    main.cpp \
    register.cpp \
    registersucess.cpp \
    talkdelegate.cpp \
    talkmessage.cpp \
    talkmodel.cpp \
    talkui.cpp

HEADERS += \
    changepassword.h \
    changesignature.h \
    changquestion.h \
    friendrequest.h \
    friendrequestdialog.h \
    friendrequestlistdelegate.h \
    friendrequestlistmodel.h \
    friendrequestmessage.h \
    friendrequestui.h \
    kuailiaowindow.h \
    login.h \
    register.h \
    registersucess.h \
    talkdelegate.h \
    talkmessage.h \
    talkmodel.h \
    talkui.h

FORMS += \
    changepassword.ui \
    changesignature.ui \
    changquestion.ui \
    friendrequest.ui \
    friendrequestdialog.ui \
    kuailiaowindow.ui \
    login.ui \
    register.ui \
    registersucess.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Pictures.qrc
