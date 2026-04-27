#pragma once
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include "models.h"

class Sidebar : public QWidget {
    Q_OBJECT
public:
    explicit Sidebar(const User &user, QWidget *parent = nullptr);
    void setActivePage(int index);

signals:
    void pageChanged(int index);
    void logoutRequested();

private:
    void setupUI(const User &user);
    QPushButton* makeNavBtn(const QString &label, int index);
    QList<QPushButton*> m_navBtns;
    int m_activeIndex = 0;
};
