#include "authwindow.h"
#include "taskboardwindow.h"
#include "databasemanager.h"
#include <QMessageBox>

AuthWindow::AuthWindow(QWidget *parent) : QMainWindow(parent) {
    this->resize(450, 550);
    this->setWindowTitle("Access - TeamTask");
    this->setStyleSheet("QMainWindow { background-color: #FAFAFA; }");

    centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setAlignment(Qt::AlignCenter);

    formCard = new QWidget(this);
    formCard->setFixedSize(360, 420);
    formCard->setStyleSheet(
        "QWidget { background-color: #FFFFFF; border-radius: 16px; border: 1px solid #E2E8F0; }"
        "QLineEdit { border: 1.5px solid #CBD5E0; border-radius: 8px; padding: 10px; "
        "background-color: #FAFAFA; font-size: 14px; color: #2D3748; }"
        "QLineEdit:focus { border: 1.5px solid #007BFF; background-color: #FFFFFF; }"
        );

    cardLayout = new QVBoxLayout(formCard);
    cardLayout->setContentsMargins(30, 40, 30, 40);
    cardLayout->setSpacing(15);

    lblTitle = new QLabel("Welcome Back", this);
    lblTitle->setAlignment(Qt::AlignCenter);
    lblTitle->setStyleSheet("font-size: 24px; font-weight: bold; color: #2D3748; border: none; margin-bottom: 10px;");

    txtUsername = new QLineEdit(this);
    txtUsername->setPlaceholderText("Username");

    txtPassword = new QLineEdit(this);
    txtPassword->setPlaceholderText("Password");
    txtPassword->setEchoMode(QLineEdit::Password);

    btnLogin = new QPushButton("Login", this);
    btnLogin->setCursor(Qt::PointingHandCursor);
    btnLogin->setStyleSheet(
        "QPushButton { background-color: #007BFF; color: white; border-radius: 8px; "
        "font-size: 15px; font-weight: bold; padding: 12px; border: none; }"
        "QPushButton:hover { background-color: #0056b3; }"
        );

    btnRegister = new QPushButton("Don't have an account? Sign Up", this);
    btnRegister->setCursor(Qt::PointingHandCursor);
    btnRegister->setStyleSheet(
        "QPushButton { background-color: transparent; color: #007BFF; "
        "font-size: 13px; border: none; font-weight: 500; text-decoration: underline; }"
        "QPushButton:hover { color: #0056b3; }"
        );

    cardLayout->addWidget(lblTitle);
    cardLayout->addWidget(txtUsername);
    cardLayout->addWidget(txtPassword);
    cardLayout->addWidget(btnLogin);
    cardLayout->addWidget(btnRegister);

    mainLayout->addWidget(formCard);

    connect(btnLogin, &QPushButton::clicked, this, &AuthWindow::onLoginClicked);
    connect(btnRegister, &QPushButton::clicked, this, &AuthWindow::onRegisterClicked);
}

void AuthWindow::onLoginClicked() {
    QString user = txtUsername->text().trimmed();
    QString pass = txtPassword->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Fields Missing", "Please enter your username and password.");
        return;
    }

    if (DatabaseManager::getInstance().loginUser(user, pass)) {
        TaskBoardWindow *board = new TaskBoardWindow(user);
        board->show();
        this->close();
    } else {
        QMessageBox::warning(this, "Access Denied", "Incorrect username or password.");
    }
}

void AuthWindow::onRegisterClicked() {
    QString user = txtUsername->text().trimmed();
    QString pass = txtPassword->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Fields Missing", "Please enter a valid username and password.");
        return;
    }

    if (DatabaseManager::getInstance().registerUser(user, pass)) {
        QMessageBox::information(this, "Success", "Registration successful! You can now log in.");
    } else {
        QMessageBox::warning(this, "Error", "Username is already taken.");
    }
}