QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# تأكدي أن أسماء الملفات هنا مطابقة لملفات مشروعك
SOURCES += \
    main.cpp \
    welcomewindow.cpp \
    authwindow.cpp \
    taskboardwindow.cpp \
    databasemanager.cpp

HEADERS += \
    welcomewindow.h \
    authwindow.h \
    taskboardwindow.h \
    databasemanager.h