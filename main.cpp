#include <QApplication>
#include "loginwindow.h"
#include "mainwindow.h"
#include "database.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Resto POS");
    app.setOrganizationName("RestoPOS");

    // Global font
    QFont font("Segoe UI", 10);
    app.setFont(font);

    // Connect database
    if (!Database::instance().connect()) {
        return -1;
    }

    // Show login
    LoginWindow login;
    if (login.exec() != QDialog::Accepted)
        return 0;

    MainWindow window(login.loggedInUser());
    window.show();

    return app.exec();
}
