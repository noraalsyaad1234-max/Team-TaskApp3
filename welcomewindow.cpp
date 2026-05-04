#include "welcomewindow.h"
#include "authwindow.h"

WelcomeWindow::WelcomeWindow(QWidget *parent) : QMainWindow(parent) {
    this->resize(450, 550);
    this->setWindowTitle("TeamTask");
    this->setStyleSheet("QMainWindow { background-color: #FAFAFA; }");

    centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(20);

    // أيقونة ترحيبية بسيطة
    lblIcon = new QLabel("📓✏️", this);
    lblIcon->setAlignment(Qt::AlignCenter);
    lblIcon->setStyleSheet("font-size: 80px; border: none;");

    // عنوان التطبيق ملون بجميع الألوان (أزرق، أخضر، أصفر، أحمر)
    lblTitle = new QLabel("TeamTask", this);
    lblTitle->setAlignment(Qt::AlignCenter);
    lblTitle->setStyleSheet(
        "QLabel { "
        "font-size: 42px; font-weight: bold; font-family: 'Segoe UI'; "
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "stop:0 #007BFF, stop:0.33 #38A169, stop:0.66 #D69E2E, stop:1 #E53E3E); "
        "-webkit-background-clip: text; color: transparent; "
        "}"
        );

    lblSubtitle = new QLabel("Organize your work beautifully", this);
    lblSubtitle->setAlignment(Qt::AlignCenter);
    lblSubtitle->setStyleSheet("font-size: 14px; color: #718096; font-family: 'Segoe UI'; border: none;");

    btnGetStarted = new QPushButton("Get Started", this);
    btnGetStarted->setFixedWidth(220);
    btnGetStarted->setCursor(Qt::PointingHandCursor);
    btnGetStarted->setStyleSheet(
        "QPushButton { "
        "background-color: #007BFF; color: white; border-radius: 12px; "
        "font-size: 16px; font-weight: bold; padding: 12px; border: none; "
        "}"
        "QPushButton:hover { background-color: #0056b3; }"
        );

    mainLayout->addWidget(lblIcon);
    mainLayout->addWidget(lblTitle);
    mainLayout->addWidget(lblSubtitle);
    mainLayout->addSpacing(25);
    mainLayout->addWidget(btnGetStarted, 0, Qt::AlignCenter);

    connect(btnGetStarted, &QPushButton::clicked, this, &WelcomeWindow::onGetStartedClicked);
}

void WelcomeWindow::onGetStartedClicked() {
    AuthWindow *auth = new AuthWindow();
    auth->show();
    this->close();
}