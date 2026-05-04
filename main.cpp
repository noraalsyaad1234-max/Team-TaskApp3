#include "welcomewindow.h"
#include "databasemanager.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // تشغيل قاعدة البيانات والتأكد من فتحها
    if (!DatabaseManager::getInstance().initialize()) {
        QMessageBox::critical(nullptr, "Database Error",
                              "Could not open connection to the database.");
        return -1;
    }

    WelcomeWindow w;
    w.show();

    return a.exec();
}