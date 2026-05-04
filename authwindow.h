#ifndef AUTHWINDOW_H
#define AUTHWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

class AuthWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit AuthWindow(QWidget *parent = nullptr);

private slots:
    void onLoginClicked();
    void onRegisterClicked();

private:
    QWidget *centralWidget;
    QWidget *formCard;
    QVBoxLayout *mainLayout;
    QVBoxLayout *cardLayout;

    QLabel *lblTitle;
    QLineEdit *txtUsername;
    QLineEdit *txtPassword;
    QPushButton *btnLogin;
    QPushButton *btnRegister;
};

#endif // AUTHWINDOW_H