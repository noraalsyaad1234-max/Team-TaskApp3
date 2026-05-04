#ifndef WELCOMEWINDOW_H
#define WELCOMEWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class WelcomeWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit WelcomeWindow(QWidget *parent = nullptr);

private slots:
    void onGetStartedClicked();

private:
    QWidget *centralWidget;
    QLabel *lblIcon;
    QLabel *lblTitle;
    QLabel *lblSubtitle;
    QPushButton *btnGetStarted;
    QVBoxLayout *mainLayout;
};

#endif // WELCOMEWINDOW_H