#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "sidebar.h"
#include "models.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(const User &user, QWidget *parent = nullptr);

private slots:
    void onPageChanged(int index);
    void onLogout();

private:
    User           m_user;
    Sidebar       *m_sidebar;
    QStackedWidget *m_stack;

    void setupUI();
    QWidget* makePlaceholder(const QString &title, const QString &icon);
};
